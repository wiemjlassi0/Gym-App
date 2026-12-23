#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <string.h>

#include "callbacks.h"
#include "trainer.h"

static void
message (App *app, GtkMessageType type, const gchar *text)
{
  GtkWidget *dialog = gtk_message_dialog_new (GTK_WINDOW (app->window),
      GTK_DIALOG_MODAL, type, GTK_BUTTONS_OK, "%s", text);

  gtk_dialog_run (GTK_DIALOG (dialog));
  gtk_widget_destroy (dialog);
}

static const gchar *
text_of (GtkWidget *entry)
{
  return gtk_entry_get_text (GTK_ENTRY (entry));
}

static guint
value_of (GtkWidget *spin)
{
  gtk_spin_button_update (GTK_SPIN_BUTTON (spin));
  return gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (spin));
}

static gchar *
stripped (GtkWidget *entry)
{
  return g_strstrip (g_strdup (text_of (entry)));
}

static Trainer *
read_form (const Form *f)
{
  Trainer *t = trainer_new ();

  t->nom = stripped (f->nom);
  t->prenom = stripped (f->prenom);
  t->jour = value_of (f->jour);
  t->mois = value_of (f->mois);
  t->annee = value_of (f->annee);
  t->telephone = stripped (f->telephone);
  t->adresse = stripped (f->adresse);
  t->code_postal = value_of (f->code_postal);
  t->email = stripped (f->email);
  t->specialite = gtk_combo_box_get_active_text (GTK_COMBO_BOX (f->specialite));
  t->sexe = g_strdup (gtk_toggle_button_get_active
                      (GTK_TOGGLE_BUTTON (f->femme)) ? "Femme" : "Homme");
  return t;
}

/* Remplit le formulaire ; t == NULL le vide. */
static void
fill_form (const Form *f, const Trainer *t)
{
  GtkTreeModel *model;
  GtkTreeIter iter;
  gboolean ok;
  gint i = 0, active = -1;

  gtk_entry_set_text (GTK_ENTRY (f->nom), t ? t->nom : "");
  gtk_entry_set_text (GTK_ENTRY (f->prenom), t ? t->prenom : "");
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (f->jour), t ? t->jour : 1);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (f->mois), t ? t->mois : 1);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (f->annee), t ? t->annee : 2000);
  gtk_entry_set_text (GTK_ENTRY (f->telephone), t ? t->telephone : "");
  gtk_entry_set_text (GTK_ENTRY (f->adresse), t ? t->adresse : "");
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (f->code_postal),
                             t ? t->code_postal : 0);
  gtk_entry_set_text (GTK_ENTRY (f->email), t ? t->email : "");

  model = gtk_combo_box_get_model (GTK_COMBO_BOX (f->specialite));
  for (ok = gtk_tree_model_get_iter_first (model, &iter); t && ok;
       ok = gtk_tree_model_iter_next (model, &iter), i++)
    {
      gchar *name;

      gtk_tree_model_get (model, &iter, 0, &name, -1);
      if (strcmp (name, t->specialite) == 0)
        active = i;
      g_free (name);
    }
  gtk_combo_box_set_active (GTK_COMBO_BOX (f->specialite), active);

  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON
      (t && strcmp (t->sexe, "Femme") == 0 ? f->femme : f->homme), TRUE);
}

static void
append_row (GtkWidget *view, const Trainer *t)
{
  GtkListStore *store = GTK_LIST_STORE (gtk_tree_view_get_model
                                        (GTK_TREE_VIEW (view)));
  GtkTreeIter iter;
  gchar *date = g_strdup_printf ("%02u/%02u/%04u", t->jour, t->mois, t->annee);
  gchar *address = g_strdup_printf ("%s %04u", t->adresse, t->code_postal);

  gtk_list_store_append (store, &iter);
  gtk_list_store_set (store, &iter,
                      COL_ID, t->id, COL_NOM, t->nom, COL_PRENOM, t->prenom,
                      COL_SPECIALITE, t->specialite, COL_DATE, date,
                      COL_TELEPHONE, t->telephone, COL_ADRESSE, address,
                      COL_EMAIL, t->email, -1);
  g_free (date);
  g_free (address);
}

/* Affiche les fiches qui correspondent à "query" et retourne leur nombre. */
static guint
fill_list (GtkWidget *view, const gchar *query)
{
  guint i, shown = 0;

  gtk_list_store_clear (GTK_LIST_STORE (gtk_tree_view_get_model
                                        (GTK_TREE_VIEW (view))));
  for (i = 0; i < trainers_count (); i++)
    {
      Trainer *t = trainers_nth (i);

      if (query == NULL || *query == '\0' || trainer_matches (t, query))
        {
          append_row (view, t);
          shown++;
        }
    }
  return shown;
}

void
refresh_lists (App *app)
{
  fill_list (app->edit_list, NULL);
  fill_list (app->delete_list, NULL);
  fill_list (app->search_list, NULL);
  gtk_label_set_text (GTK_LABEL (app->search_status), "");
}

static guint
selected_id (GtkWidget *view)
{
  GtkTreeSelection *selection;
  GtkTreeModel *model;
  GtkTreeIter iter;
  guint id = 0;

  selection = gtk_tree_view_get_selection (GTK_TREE_VIEW (view));
  if (gtk_tree_selection_get_selected (selection, &model, &iter))
    gtk_tree_model_get (model, &iter, COL_ID, &id, -1);
  return id;
}

/* Vérifie la fiche ; affiche l'erreur et la libère si elle est refusée. */
static gboolean
accept (App *app, Trainer *t, guint except_id)
{
  const gchar *problem = trainer_validate (t);

  if (problem == NULL && trainers_email_used (t->email, except_id))
    problem = "Cette adresse e-mail appartient déjà à un autre entraîneur.";
  if (problem == NULL)
    return TRUE;

  message (app, GTK_MESSAGE_WARNING, problem);
  trainer_free (t);
  return FALSE;
}

static void
report (App *app, GError *error)
{
  message (app, GTK_MESSAGE_ERROR, error->message);
  g_error_free (error);
}

void
on_save_clicked (GtkWidget *widget, App *app)
{
  Trainer *t = read_form (&app->add);
  GError *error = NULL;

  if (!accept (app, t, 0))
    return;
  if (!trainers_add (t, &error))
    {
      report (app, error);
      return;
    }
  refresh_lists (app);
  fill_form (&app->add, NULL);
  message (app, GTK_MESSAGE_INFO, "Entraîneur enregistré.");
}

void
on_reset_clicked (GtkWidget *widget, App *app)
{
  fill_form (&app->add, NULL);
}

void
on_add_cancel_clicked (GtkWidget *widget, App *app)
{
  fill_form (&app->add, NULL);
  gtk_widget_grab_focus (app->add.nom);
}

void
on_edit_search_clicked (GtkWidget *widget, App *app)
{
  if (fill_list (app->edit_list, text_of (app->edit_query)) == 0)
    message (app, GTK_MESSAGE_INFO, "Aucun entraîneur trouvé.");
}

static void
load_trainer (App *app, guint id)
{
  Trainer *t = trainers_find (id);

  if (t == NULL)
    {
      message (app, GTK_MESSAGE_WARNING, "Sélectionnez un entraîneur.");
      return;
    }
  app->edit_id = id;
  fill_form (&app->edit, t);
}

void
on_load_clicked (GtkWidget *widget, App *app)
{
  load_trainer (app, selected_id (app->edit_list));
}

void
on_edit_row_activated (GtkTreeView *view, GtkTreePath *path,
                       GtkTreeViewColumn *column, App *app)
{
  load_trainer (app, selected_id (GTK_WIDGET (view)));
}

void
on_update_clicked (GtkWidget *widget, App *app)
{
  Trainer *t;
  GError *error = NULL;

  if (app->edit_id == 0)
    {
      message (app, GTK_MESSAGE_WARNING, "Chargez d'abord un entraîneur.");
      return;
    }
  t = read_form (&app->edit);
  if (!accept (app, t, app->edit_id))
    return;
  if (!trainers_update (app->edit_id, t, &error))
    {
      report (app, error);
      return;
    }
  refresh_lists (app);
  message (app, GTK_MESSAGE_INFO, "Coordonnées mises à jour.");
}

void
on_edit_cancel_clicked (GtkWidget *widget, App *app)
{
  app->edit_id = 0;
  fill_form (&app->edit, NULL);
  gtk_entry_set_text (GTK_ENTRY (app->edit_query), "");
  fill_list (app->edit_list, NULL);
}

void
on_delete_clicked (GtkWidget *widget, App *app)
{
  guint id = selected_id (app->delete_list);
  Trainer *t = trainers_find (id);
  GtkWidget *dialog;
  GError *error = NULL;
  gint answer;

  if (t == NULL)
    {
      message (app, GTK_MESSAGE_WARNING, "Sélectionnez un entraîneur.");
      return;
    }

  dialog = gtk_message_dialog_new (GTK_WINDOW (app->window), GTK_DIALOG_MODAL,
      GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO,
      "Voulez-vous vraiment supprimer %s %s ?", t->prenom, t->nom);
  gtk_window_set_title (GTK_WINDOW (dialog), "Vérification de la suppression");
  gtk_dialog_set_default_response (GTK_DIALOG (dialog), GTK_RESPONSE_NO);
  answer = gtk_dialog_run (GTK_DIALOG (dialog));
  gtk_widget_destroy (dialog);
  if (answer != GTK_RESPONSE_YES)
    return;

  if (!trainers_remove (id, &error))
    {
      report (app, error);
      return;
    }
  if (app->edit_id == id)
    {
      app->edit_id = 0;
      fill_form (&app->edit, NULL);
    }
  refresh_lists (app);
}

void
on_search_clicked (GtkWidget *widget, App *app)
{
  guint n = fill_list (app->search_list, text_of (app->search_query));
  gchar *status = g_strdup_printf ("%u entraîneur(s) trouvé(s)", n);

  gtk_label_set_text (GTK_LABEL (app->search_status), status);
  g_free (status);
}

void
on_previous_clicked (GtkWidget *widget, App *app)
{
  gtk_notebook_prev_page (GTK_NOTEBOOK (app->notebook));
}

void
on_next_clicked (GtkWidget *widget, App *app)
{
  gtk_notebook_next_page (GTK_NOTEBOOK (app->notebook));
}

void
on_quit_clicked (GtkWidget *widget, App *app)
{
  gtk_widget_destroy (app->window);
}
