/* Données des entraîneurs : liste en mémoire et sauvegarde dans un fichier. */
#ifndef TRAINER_H
#define TRAINER_H

#include <glib.h>

typedef struct
{
  guint  id;
  gchar *nom;
  gchar *prenom;
  guint  jour, mois, annee;
  gchar *telephone;
  gchar *adresse;
  guint  code_postal;
  gchar *email;
  gchar *specialite;
  gchar *sexe;          /* "Homme" ou "Femme" */
} Trainer;

Trainer *trainer_new  (void);
void     trainer_free (Trainer *t);

/* Retourne NULL si la fiche est valide, sinon un message d'erreur. */
const gchar *trainer_validate (const Trainer *t);

/* Charge le fichier (un fichier absent donne une liste vide). */
gboolean trainers_load (const gchar *path, GError **error);
void     trainers_clear (void);

/* La liste prend possession de la fiche. Les trois fonctions suivantes
 * enregistrent le fichier ; en cas d'échec la liste reste inchangée. */
gboolean trainers_add    (Trainer *t, GError **error);
gboolean trainers_update (guint id, Trainer *t, GError **error);
gboolean trainers_remove (guint id, GError **error);

guint    trainers_count (void);
Trainer *trainers_nth   (guint i);
Trainer *trainers_find  (guint id);

/* Vrai si l'e-mail est déjà utilisé par un autre entraîneur. */
gboolean trainers_email_used (const gchar *email, guint except_id);

/* Vrai si "needle" figure dans "Prénom Nom", "Nom Prénom" ou l'e-mail. */
gboolean trainer_matches (const Trainer *t, const gchar *needle);

#endif
