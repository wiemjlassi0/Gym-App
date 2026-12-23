#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <glib/gstdio.h>

#include "trainer.h"

#define FIELDS 11

static GPtrArray *list = NULL;
static gchar     *file_path = NULL;
static guint      next_id = 1;

Trainer *
trainer_new (void)
{
  return g_new0 (Trainer, 1);
}

void
trainer_free (Trainer *t)
{
  if (t == NULL)
    return;
  g_free (t->nom);
  g_free (t->prenom);
  g_free (t->telephone);
  g_free (t->adresse);
  g_free (t->email);
  g_free (t->specialite);
  g_free (t->sexe);
  g_free (t);
}

static gboolean
is_blank (const gchar *s)
{
  if (s == NULL)
    return TRUE;
  while (*s != '\0' && g_ascii_isspace (*s))
    s++;
  return *s == '\0';
}

static gboolean
valid_phone (const gchar *s)
{
  guint digits = 0;

  for (; s != NULL && *s != '\0'; s++)
    {
      if (g_ascii_isdigit (*s))
        digits++;
      else if (*s != ' ' && *s != '+')
        return FALSE;
    }
  return digits >= 8 && digits <= 15;
}

static gboolean
valid_email (const gchar *s)
{
  const gchar *at, *dot;

  if (s == NULL || strchr (s, ' ') != NULL)
    return FALSE;
  at = strchr (s, '@');
  if (at == NULL || at == s || strchr (at + 1, '@') != NULL)
    return FALSE;
  dot = strrchr (at + 1, '.');
  return dot != NULL && dot != at + 1 && dot[1] != '\0';
}

const gchar *
trainer_validate (const Trainer *t)
{
  GDate birth, today;

  if (is_blank (t->nom))
    return "Le nom est obligatoire.";
  if (is_blank (t->prenom))
    return "Le prénom est obligatoire.";
  if (!g_date_valid_dmy (t->jour, t->mois, t->annee))
    return "La date de naissance n'existe pas.";

  g_date_clear (&birth, 1);
  g_date_clear (&today, 1);
  g_date_set_dmy (&birth, t->jour, t->mois, t->annee);
  g_date_set_time_t (&today, time (NULL));
  if (g_date_compare (&birth, &today) >= 0)
    return "La date de naissance doit être dans le passé.";

  if (!valid_phone (t->telephone))
    return "Le numéro de téléphone doit contenir de 8 à 15 chiffres.";
  if (!valid_email (t->email))
    return "L'adresse e-mail n'est pas valide.";
  if (is_blank (t->specialite))
    return "Choisissez une spécialité.";
  return NULL;
}

/* Les tabulations et retours à la ligne séparent les champs du fichier. */
static void
append_field (GString *out, const gchar *value, gchar end)
{
  const gchar *p;

  for (p = value ? value : ""; *p != '\0'; p++)
    g_string_append_c (out, (*p == '\t' || *p == '\n' || *p == '\r') ? ' ' : *p);
  g_string_append_c (out, end);
}

static gboolean
save (GError **error)
{
  GString *out = g_string_new (NULL);
  gboolean ok;
  guint i;

  for (i = 0; i < list->len; i++)
    {
      Trainer *t = g_ptr_array_index (list, i);

      g_string_append_printf (out, "%u\t", t->id);
      append_field (out, t->nom, '\t');
      append_field (out, t->prenom, '\t');
      g_string_append_printf (out, "%u\t%u\t%u\t", t->jour, t->mois, t->annee);
      append_field (out, t->telephone, '\t');
      append_field (out, t->adresse, '\t');
      g_string_append_printf (out, "%u\t", t->code_postal);
      append_field (out, t->email, '\t');
      append_field (out, t->specialite, '\t');
      append_field (out, t->sexe, '\n');
    }

  /* g_file_set_contents écrit un fichier temporaire puis le renomme. */
  ok = g_file_set_contents (file_path, out->str, out->len, error);
  g_string_free (out, TRUE);
  return ok;
}

void
trainers_clear (void)
{
  guint i;

  if (list == NULL)
    return;
  for (i = 0; i < list->len; i++)
    trainer_free (g_ptr_array_index (list, i));
  g_ptr_array_free (list, TRUE);
  list = NULL;
  g_free (file_path);
  file_path = NULL;
  next_id = 1;
}

gboolean
trainers_load (const gchar *path, GError **error)
{
  gchar *content = NULL;
  gchar **lines;
  GError *err = NULL;
  guint i;

  trainers_clear ();
  list = g_ptr_array_new ();
  file_path = g_strdup (path);

  if (!g_file_get_contents (path, &content, NULL, &err))
    {
      if (g_error_matches (err, G_FILE_ERROR, G_FILE_ERROR_NOENT))
        {
          g_error_free (err);
          return TRUE;
        }
      g_propagate_error (error, err);
      return FALSE;
    }

  lines = g_strsplit (content, "\n", -1);
  for (i = 0; lines[i] != NULL; i++)
    {
      gchar **f;
      Trainer *t;

      g_strchomp (lines[i]);
      if (lines[i][0] == '\0')
        continue;

      f = g_strsplit (lines[i], "\t", -1);
      if (g_strv_length (f) != FIELDS + 1)
        {
          /* Refuser plutôt que d'écraser des données au prochain enregistrement. */
          g_set_error (error, G_FILE_ERROR, G_FILE_ERROR_INVAL,
                       "Ligne %u illisible dans %s", i + 1, path);
          g_strfreev (f);
          g_strfreev (lines);
          g_free (content);
          return FALSE;
        }

      t = trainer_new ();
      t->id = strtoul (f[0], NULL, 10);
      t->nom = g_strdup (f[1]);
      t->prenom = g_strdup (f[2]);
      t->jour = strtoul (f[3], NULL, 10);
      t->mois = strtoul (f[4], NULL, 10);
      t->annee = strtoul (f[5], NULL, 10);
      t->telephone = g_strdup (f[6]);
      t->adresse = g_strdup (f[7]);
      t->code_postal = strtoul (f[8], NULL, 10);
      t->email = g_strdup (f[9]);
      t->specialite = g_strdup (f[10]);
      t->sexe = g_strdup (f[11]);
      g_ptr_array_add (list, t);
      if (t->id >= next_id)
        next_id = t->id + 1;
      g_strfreev (f);
    }

  g_strfreev (lines);
  g_free (content);
  return TRUE;
}

guint
trainers_count (void)
{
  return list ? list->len : 0;
}

Trainer *
trainers_nth (guint i)
{
  return i < trainers_count () ? g_ptr_array_index (list, i) : NULL;
}

static gint
index_of (guint id)
{
  guint i;

  for (i = 0; i < trainers_count (); i++)
    if (trainers_nth (i)->id == id)
      return i;
  return -1;
}

Trainer *
trainers_find (guint id)
{
  gint i = index_of (id);

  return i < 0 ? NULL : trainers_nth (i);
}

gboolean
trainers_add (Trainer *t, GError **error)
{
  t->id = next_id;
  g_ptr_array_add (list, t);
  if (!save (error))
    {
      g_ptr_array_remove_index (list, list->len - 1);
      trainer_free (t);
      return FALSE;
    }
  next_id++;
  return TRUE;
}

gboolean
trainers_update (guint id, Trainer *t, GError **error)
{
  gint i = index_of (id);
  Trainer *old;

  if (i < 0)
    {
      g_set_error (error, G_FILE_ERROR, G_FILE_ERROR_FAILED,
                   "Cet entraîneur n'existe plus.");
      trainer_free (t);
      return FALSE;
    }

  old = g_ptr_array_index (list, i);
  t->id = id;
  g_ptr_array_index (list, i) = t;
  if (!save (error))
    {
      g_ptr_array_index (list, i) = old;
      trainer_free (t);
      return FALSE;
    }
  trainer_free (old);
  return TRUE;
}

gboolean
trainers_remove (guint id, GError **error)
{
  gint i = index_of (id);
  Trainer *old;
  guint j;

  if (i < 0)
    {
      g_set_error (error, G_FILE_ERROR, G_FILE_ERROR_FAILED,
                   "Cet entraîneur n'existe plus.");
      return FALSE;
    }

  old = g_ptr_array_remove_index (list, i);
  if (!save (error))
    {
      /* Remettre la fiche à sa place. */
      g_ptr_array_add (list, NULL);
      for (j = list->len - 1; j > (guint) i; j--)
        g_ptr_array_index (list, j) = g_ptr_array_index (list, j - 1);
      g_ptr_array_index (list, i) = old;
      return FALSE;
    }
  trainer_free (old);
  return TRUE;
}

gboolean
trainers_email_used (const gchar *email, guint except_id)
{
  guint i;

  for (i = 0; i < trainers_count (); i++)
    {
      Trainer *t = trainers_nth (i);

      if (t->id != except_id && g_ascii_strcasecmp (t->email, email) == 0)
        return TRUE;
    }
  return FALSE;
}

static gboolean
contains (const gchar *haystack, const gchar *needle)
{
  gchar *h = g_utf8_casefold (haystack, -1);
  gchar *n = g_utf8_casefold (needle, -1);
  gboolean found = strstr (h, n) != NULL;

  g_free (h);
  g_free (n);
  return found;
}

gboolean
trainer_matches (const Trainer *t, const gchar *needle)
{
  gchar *a = g_strdup_printf ("%s %s", t->prenom, t->nom);
  gchar *b = g_strdup_printf ("%s %s", t->nom, t->prenom);
  gboolean found = contains (a, needle) || contains (b, needle)
                   || contains (t->email, needle);

  g_free (a);
  g_free (b);
  return found;
}
