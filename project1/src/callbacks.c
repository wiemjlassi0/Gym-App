#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <string.h>

#include "callbacks.h"
#include "trainer.h"

extern App app_data;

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

/* La spécialité se trouve dans la zone de saisie de la liste déroulante. */
static GtkWidget *
combo_entry (GtkWidget *combo)
{
  return gtk_bin_get_child (GTK_BIN (combo));
}

/* "sexe" sert quand le formulaire n'a pas de boutons radio. */
static Trainer *
read_form (const Form *f, const gchar *sexe)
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
  t->specialite = stripped (combo_entry (f->specialite));
  if (f->femme != NULL)
    sexe = gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (f->femme))
           ? "Femme" : "Homme";
  t->sexe = g_strdup (sexe);
  return t;
}

/* Remplit le formulaire ; t == NULL le vide. */
static void
fill_form (const Form *f, const Trainer *t)
{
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
  gtk_combo_box_set_active (GTK_COMBO_BOX (f->specialite), -1);
  gtk_entry_set_text (GTK_ENTRY (combo_entry (f->specialite)),
                      t ? t->specialite : "");
  if (f->femme != NULL)
    gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON
        (t && strcmp (t->sexe, "Femme") == 0 ? f->femme : f->homme), TRUE);
}

static gboolean
wanted (const Trainer *t, const gchar *query)
{
  return query == NULL || *query == '\0' || trainer_matches (t, query);
}

/* Onglet Modifier (GtkTreeView). */
static guint
fill_edit_list (App *app, const gchar *query)
{
  GtkListStore *store = GTK_LIST_STORE (gtk_tree_view_get_model
                                        (GTK_TREE_VIEW (app->edit_list)));
  GtkTreeIter iter;
  guint i, shown = 0;

  gtk_list_store_clear (store);
  for (i = 0; i < trainers_count (); i++)
    {
      Trainer *t = trainers_nth (i);

      if (!wanted (t, query))
        continue;
      gtk_list_store_append (store, &iter);
      gtk_list_store_set (store, &iter, 0, t->id, 1, t->nom, 2, t->prenom,
                          3, t->specialite, -1);
      shown++;
    }
  return shown;
}

/* Onglet Supprimer (GtkCList). */
static void
fill_delete_list (App *app)
{
  GtkCList *list = GTK_CLIST (app->delete_list);
  guint i;

  gtk_clist_clear (list);
  for (i = 0; i < trainers_count (); i++)
    {
      Trainer *t = trainers_nth (i);
      gchar *cells[] = { t->nom, t->prenom, t->specialite };
      gint row = gtk_clist_append (list, cells);

      gtk_clist_set_row_data (list, row, GUINT_TO_POINTER (t->id));
    }
}

/* Onglet Rechercher (GtkCTree). */
static guint
fill_search_tree (App *app, const gchar *query)
{
  GtkCTree *tree = GTK_CTREE (app->search_tree);
  guint i, shown = 0;

  gtk_clist_clear (GTK_CLIST (tree));
  for (i = 0; i < trainers_count (); i++)
    {
      Trainer *t = trainers_nth (i);
      gchar *cells[] = { t->nom, t->prenom, t->specialite };

      if (!wanted (t, query))
        continue;
      gtk_ctree_insert_node (tree, NULL, NULL, cells, 0, NULL, NULL,
                             NULL, NULL, TRUE, FALSE);
      shown++;
    }
  return shown;
}

void
refresh_lists (App *app)
{
  fill_edit_list (app, NULL);
  fill_delete_list (app);
  fill_search_tree (app, NULL);
}

static guint
selected_edit_id (App *app)
{
  GtkTreeSelection *selection;
  GtkTreeModel *model;
  GtkTreeIter iter;
  guint id = 0;

  selection = gtk_tree_view_get_selection (GTK_TREE_VIEW (app->edit_list));
  if (gtk_tree_selection_get_selected (selection, &model, &iter))
    gtk_tree_model_get (model, &iter, 0, &id, -1);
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

/* Les fonctions suivantes sont appelées par les signaux du fichier Glade. */

void
on_save_clicked (GtkWidget *widget, gpointer data)
{
  App *app = &app_data;
  Trainer *t = read_form (&app->add, "Homme");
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
on_reset_clicked (GtkWidget *widget, gpointer data)
{
  fill_form (&app_data.add, NULL);
}

void
on_add_cancel_clicked (GtkWidget *widget, gpointer data)
{
  fill_form (&app_data.add, NULL);
  gtk_widget_grab_focus (app_data.add.nom);
}

void
on_edit_search_clicked (GtkWidget *widget, gpointer data)
{
  App *app = &app_data;

  if (fill_edit_list (app, text_of (app->edit_query)) == 0)
    message (app, GTK_MESSAGE_INFO, "Aucun entraîneur trouvé.");
}

void
on_load_clicked (GtkWidget *widget, gpointer data)
{
  App *app = &app_data;
  Trainer *t = trainers_find (selected_edit_id (app));

  if (t == NULL)
    {
      message (app, GTK_MESSAGE_WARNING, "Sélectionnez un entraîneur.");
      return;
    }
  app->edit_id = t->id;
  fill_form (&app->edit, t);
  gtk_notebook_set_current_page (GTK_NOTEBOOK (app->edit_notebook), 0);
}

void
on_update_clicked (GtkWidget *widget, gpointer data)
{
  App *app = &app_data;
  Trainer *old = trainers_find (app->edit_id);
  Trainer *t;
  GError *error = NULL;

  if (old == NULL)
    {
      message (app, GTK_MESSAGE_WARNING, "Chargez d'abord un entraîneur.");
      return;
    }
  t = read_form (&app->edit, old->sexe);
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
on_edit_cancel_clicked (GtkWidget *widget, gpointer data)
{
  App *app = &app_data;

  app->edit_id = 0;
  fill_form (&app->edit, NULL);
  gtk_entry_set_text (GTK_ENTRY (app->edit_query), "");
  fill_edit_list (app, NULL);
}

/* Ouvre la fenêtre de confirmation de la maquette. */
void
on_delete_clicked (GtkWidget *widget, gpointer data)
{
  App *app = &app_data;
  GtkCList *list = GTK_CLIST (app->delete_list);

  if (list->selection == NULL)
    {
      message (app, GTK_MESSAGE_WARNING, "Sélectionnez un entraîneur.");
      return;
    }
  app->delete_id = GPOINTER_TO_UINT (gtk_clist_get_row_data
      (list, GPOINTER_TO_INT (list->selection->data)));
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (app->delete_yes), FALSE);
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (app->delete_no), FALSE);
  gtk_widget_show (app->delete_window);
}

static void
close_delete_window (App *app)
{
  app->delete_id = 0;
  gtk_widget_hide (app->delete_window);
}

void
on_delete_yes_toggled (GtkToggleButton *button, gpointer data)
{
  App *app = &app_data;
  guint id = app->delete_id;
  GError *error = NULL;

  if (!gtk_toggle_button_get_active (button) || id == 0)
    return;
  close_delete_window (app);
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
on_delete_no_toggled (GtkToggleButton *button, gpointer data)
{
  if (gtk_toggle_button_get_active (button))
    close_delete_window (&app_data);
}

void
on_delete_close_clicked (GtkWidget *widget, gpointer data)
{
  close_delete_window (&app_data);
}

/* TRUE : la fenêtre est seulement cachée, pas détruite. */
gboolean
on_delete_window_delete (GtkWidget *widget, GdkEvent *event, gpointer data)
{
  close_delete_window (&app_data);
  return TRUE;
}

void
on_search_clicked (GtkWidget *widget, gpointer data)
{
  App *app = &app_data;

  if (fill_search_tree (app, text_of (app->search_query)) == 0)
    message (app, GTK_MESSAGE_INFO, "Aucun entraîneur trouvé.");
}

void
on_previous_clicked (GtkWidget *widget, gpointer data)
{
  gtk_notebook_prev_page (GTK_NOTEBOOK (app_data.notebook));
}

void
on_next_clicked (GtkWidget *widget, gpointer data)
{
  gtk_notebook_next_page (GTK_NOTEBOOK (app_data.notebook));
}

void
on_quit_clicked (GtkWidget *widget, gpointer data)
{
  gtk_widget_destroy (app_data.window);
}

void
on_window_destroy (GtkWidget *widget, gpointer data)
{
  gtk_main_quit ();
}
