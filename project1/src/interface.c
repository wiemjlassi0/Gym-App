#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include "interface.h"
#include "callbacks.h"

static const gchar *specialites[] = {
  "Musculation", "Cardio Training", "CrossFit", "Zumba", "Yoga", "Pilates",
  "Boxe Fitness", "Step/Aérobic", "Vélo Indoor", "Stretching Souplesse",
  "Krav Maga/Self-Defence", NULL
};

static GtkWidget *
button (const gchar *stock, const gchar *text, GCallback callback, App *app)
{
  GtkWidget *b = gtk_button_new_with_label (text);

  gtk_button_set_image (GTK_BUTTON (b),
                        gtk_image_new_from_stock (stock, GTK_ICON_SIZE_BUTTON));
  g_signal_connect (b, "clicked", callback, app);
  return b;
}

static GtkWidget *
button_box (void)
{
  GtkWidget *box = gtk_hbutton_box_new ();

  gtk_button_box_set_layout (GTK_BUTTON_BOX (box), GTK_BUTTONBOX_CENTER);
  gtk_box_set_spacing (GTK_BOX (box), 12);
  return box;
}

static GtkWidget *
heading (const gchar *text)
{
  GtkWidget *label = gtk_label_new (NULL);
  gchar *markup = g_markup_printf_escaped (
      "<span foreground=\"#2E8B57\" size=\"large\"><b>%s</b></span>", text);

  gtk_label_set_markup (GTK_LABEL (label), markup);
  g_free (markup);
  return label;
}

static void
row (GtkWidget *table, guint line, const gchar *text, GtkWidget *field)
{
  GtkWidget *label = gtk_label_new (text);

  gtk_misc_set_alignment (GTK_MISC (label), 0.0, 0.5);
  gtk_table_attach (GTK_TABLE (table), label, 0, 1, line, line + 1,
                    GTK_FILL, GTK_FILL, 0, 0);
  gtk_table_attach (GTK_TABLE (table), field, 1, 2, line, line + 1,
                    GTK_EXPAND | GTK_FILL, GTK_FILL, 0, 0);
}

static GtkWidget *
create_form (Form *f)
{
  GtkWidget *table = gtk_table_new (8, 2, FALSE);
  GtkWidget *date = gtk_hbox_new (FALSE, 6);
  GtkWidget *address = gtk_hbox_new (FALSE, 6);
  GtkWidget *sex = gtk_hbox_new (FALSE, 12);
  guint i;

  gtk_table_set_row_spacings (GTK_TABLE (table), 8);
  gtk_table_set_col_spacings (GTK_TABLE (table), 12);

  f->nom = gtk_entry_new ();
  f->prenom = gtk_entry_new ();
  f->telephone = gtk_entry_new ();
  f->adresse = gtk_entry_new ();
  f->email = gtk_entry_new ();

  f->jour = gtk_spin_button_new_with_range (1, 31, 1);
  f->mois = gtk_spin_button_new_with_range (1, 12, 1);
  f->annee = gtk_spin_button_new_with_range (1940, 2020, 1);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (f->annee), 2000);
  gtk_box_pack_start (GTK_BOX (date), f->jour, FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (date), f->mois, FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (date), f->annee, FALSE, FALSE, 0);

  f->code_postal = gtk_spin_button_new_with_range (0, 9999, 1);
  gtk_box_pack_start (GTK_BOX (address), f->adresse, TRUE, TRUE, 0);
  gtk_box_pack_start (GTK_BOX (address), f->code_postal, FALSE, FALSE, 0);

  f->specialite = gtk_combo_box_new_text ();
  for (i = 0; specialites[i] != NULL; i++)
    gtk_combo_box_append_text (GTK_COMBO_BOX (f->specialite), specialites[i]);

  f->homme = gtk_radio_button_new_with_label (NULL, "Homme");
  f->femme = gtk_radio_button_new_with_label_from_widget
      (GTK_RADIO_BUTTON (f->homme), "Femme");
  gtk_box_pack_start (GTK_BOX (sex), f->homme, FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (sex), f->femme, FALSE, FALSE, 0);

  row (table, 0, "Nom :", f->nom);
  row (table, 1, "Prénom :", f->prenom);
  row (table, 2, "Date de naissance (j/m/a) :", date);
  row (table, 3, "Téléphone :", f->telephone);
  row (table, 4, "Adresse et code postal :", address);
  row (table, 5, "Adresse e-mail :", f->email);
  row (table, 6, "Spécialité :", f->specialite);
  row (table, 7, "Sexe :", sex);
  return table;
}

/* Crée une liste ; "n" colonnes à afficher, données par "cols". */
static GtkWidget *
create_list (const gint *cols, guint n, GtkWidget **scroll)
{
  static const gchar *titles[N_COLS] = {
    "", "Nom", "Prénom", "Spécialité", "Date de naissance",
    "Téléphone", "Adresse", "Adresse e-mail"
  };
  GtkListStore *store;
  GtkWidget *view;
  guint i;

  store = gtk_list_store_new (N_COLS, G_TYPE_UINT, G_TYPE_STRING,
                              G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                              G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
  view = gtk_tree_view_new_with_model (GTK_TREE_MODEL (store));
  g_object_unref (store);

  for (i = 0; i < n; i++)
    {
      GtkTreeViewColumn *column = gtk_tree_view_column_new_with_attributes (
          titles[cols[i]], gtk_cell_renderer_text_new (), "text", cols[i], NULL);

      gtk_tree_view_column_set_resizable (column, TRUE);
      gtk_tree_view_column_set_sort_column_id (column, cols[i]);
      gtk_tree_view_append_column (GTK_TREE_VIEW (view), column);
    }

  *scroll = gtk_scrolled_window_new (NULL, NULL);
  gtk_scrolled_window_set_policy (GTK_SCROLLED_WINDOW (*scroll),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
  gtk_scrolled_window_set_shadow_type (GTK_SCROLLED_WINDOW (*scroll),
                                       GTK_SHADOW_IN);
  gtk_container_add (GTK_CONTAINER (*scroll), view);
  return view;
}

static GtkWidget *
page (void)
{
  GtkWidget *box = gtk_vbox_new (FALSE, 12);

  gtk_container_set_border_width (GTK_CONTAINER (box), 12);
  return box;
}

static GtkWidget *
create_add_page (App *app)
{
  GtkWidget *box = page ();
  GtkWidget *buttons = button_box ();

  gtk_box_pack_start (GTK_BOX (box),
                      heading ("Voulez-vous ajouter un entraîneur ?"),
                      FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (box), create_form (&app->add), FALSE, FALSE, 0);

  gtk_container_add (GTK_CONTAINER (buttons),
      button (GTK_STOCK_APPLY, "Enregistrer", G_CALLBACK (on_save_clicked), app));
  gtk_container_add (GTK_CONTAINER (buttons),
      button (GTK_STOCK_REFRESH, "Réinitialiser", G_CALLBACK (on_reset_clicked), app));
  gtk_container_add (GTK_CONTAINER (buttons),
      button (GTK_STOCK_CANCEL, "Annuler", G_CALLBACK (on_add_cancel_clicked), app));
  gtk_box_pack_end (GTK_BOX (box), buttons, FALSE, FALSE, 0);
  return box;
}

static GtkWidget *
create_edit_page (App *app)
{
  static const gint cols[] = { COL_NOM, COL_PRENOM, COL_SPECIALITE };
  GtkWidget *box = page ();
  GtkWidget *middle = gtk_hbox_new (FALSE, 12);
  GtkWidget *search = gtk_hbox_new (FALSE, 8);
  GtkWidget *buttons = button_box ();
  GtkWidget *scroll;

  gtk_box_pack_start (GTK_BOX (box),
                      heading ("Voulez-vous modifier des coordonnées ?"),
                      FALSE, FALSE, 0);

  app->edit_list = create_list (cols, G_N_ELEMENTS (cols), &scroll);
  gtk_widget_set_size_request (scroll, 280, -1);
  g_signal_connect (app->edit_list, "row-activated",
                    G_CALLBACK (on_edit_row_activated), app);
  gtk_box_pack_start (GTK_BOX (middle), scroll, TRUE, TRUE, 0);
  gtk_box_pack_start (GTK_BOX (middle), create_form (&app->edit), FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (box), middle, TRUE, TRUE, 0);

  app->edit_query = gtk_entry_new ();
  g_signal_connect (app->edit_query, "activate",
                    G_CALLBACK (on_edit_search_clicked), app);
  gtk_box_pack_start (GTK_BOX (search), gtk_label_new ("Nom ou adresse e-mail :"),
                      FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (search), app->edit_query, TRUE, TRUE, 0);
  gtk_box_pack_start (GTK_BOX (search),
      button (GTK_STOCK_FIND, "Rechercher", G_CALLBACK (on_edit_search_clicked), app),
      FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (search),
      button (GTK_STOCK_OPEN, "Charger", G_CALLBACK (on_load_clicked), app),
      FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (box), search, FALSE, FALSE, 0);

  gtk_container_add (GTK_CONTAINER (buttons),
      button (GTK_STOCK_YES, "Mettre à jour", G_CALLBACK (on_update_clicked), app));
  gtk_container_add (GTK_CONTAINER (buttons),
      button (GTK_STOCK_CANCEL, "Annuler", G_CALLBACK (on_edit_cancel_clicked), app));
  gtk_box_pack_start (GTK_BOX (box), buttons, FALSE, FALSE, 0);
  return box;
}

static GtkWidget *
create_delete_page (App *app)
{
  static const gint cols[] = { COL_NOM, COL_PRENOM, COL_SPECIALITE, COL_EMAIL };
  GtkWidget *box = page ();
  GtkWidget *buttons = button_box ();
  GtkWidget *scroll;

  gtk_box_pack_start (GTK_BOX (box),
                      heading ("Sélectionnez l'entraîneur à supprimer"),
                      FALSE, FALSE, 0);
  app->delete_list = create_list (cols, G_N_ELEMENTS (cols), &scroll);
  gtk_box_pack_start (GTK_BOX (box), scroll, TRUE, TRUE, 0);
  gtk_container_add (GTK_CONTAINER (buttons),
      button (GTK_STOCK_DELETE, "Supprimer", G_CALLBACK (on_delete_clicked), app));
  gtk_box_pack_start (GTK_BOX (box), buttons, FALSE, FALSE, 0);
  return box;
}

static GtkWidget *
create_search_page (App *app)
{
  static const gint cols[] = {
    COL_NOM, COL_PRENOM, COL_SPECIALITE, COL_DATE,
    COL_TELEPHONE, COL_ADRESSE, COL_EMAIL
  };
  GtkWidget *box = page ();
  GtkWidget *search = gtk_hbox_new (FALSE, 8);
  GtkWidget *scroll;

  gtk_box_pack_start (GTK_BOX (box), heading ("Rechercher un entraîneur"),
                      FALSE, FALSE, 0);
  app->search_list = create_list (cols, G_N_ELEMENTS (cols), &scroll);
  gtk_box_pack_start (GTK_BOX (box), scroll, TRUE, TRUE, 0);

  app->search_status = gtk_label_new ("");
  gtk_box_pack_start (GTK_BOX (box), app->search_status, FALSE, FALSE, 0);

  app->search_query = gtk_entry_new ();
  g_signal_connect (app->search_query, "activate",
                    G_CALLBACK (on_search_clicked), app);
  gtk_box_pack_start (GTK_BOX (search), gtk_label_new ("Entrez un nom complet :"),
                      FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (search), app->search_query, TRUE, TRUE, 0);
  gtk_box_pack_start (GTK_BOX (search),
      button (GTK_STOCK_FIND, "Rechercher", G_CALLBACK (on_search_clicked), app),
      FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (box), search, FALSE, FALSE, 0);
  return box;
}

GtkWidget *
create_main_window (App *app)
{
  GtkWidget *box = gtk_vbox_new (FALSE, 8);
  GtkWidget *buttons = button_box ();
  GtkNotebook *notebook;

  app->window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
  gtk_window_set_title (GTK_WINDOW (app->window), "Gestion des Entraîneurs");
  gtk_window_set_default_size (GTK_WINDOW (app->window), 860, 560);
  gtk_window_set_position (GTK_WINDOW (app->window), GTK_WIN_POS_CENTER);
  gtk_container_set_border_width (GTK_CONTAINER (app->window), 8);
  g_signal_connect (app->window, "destroy", G_CALLBACK (gtk_main_quit), NULL);

  app->notebook = gtk_notebook_new ();
  notebook = GTK_NOTEBOOK (app->notebook);
  gtk_notebook_append_page (notebook, create_add_page (app),
                            gtk_label_new ("Ajouter"));
  gtk_notebook_append_page (notebook, create_edit_page (app),
                            gtk_label_new ("Modifier"));
  gtk_notebook_append_page (notebook, create_delete_page (app),
                            gtk_label_new ("Supprimer"));
  gtk_notebook_append_page (notebook, create_search_page (app),
                            gtk_label_new ("Rechercher"));
  gtk_box_pack_start (GTK_BOX (box), app->notebook, TRUE, TRUE, 0);

  gtk_container_add (GTK_CONTAINER (buttons),
      button (GTK_STOCK_GO_BACK, "Précédent", G_CALLBACK (on_previous_clicked), app));
  gtk_container_add (GTK_CONTAINER (buttons),
      button (GTK_STOCK_GO_FORWARD, "Suivant", G_CALLBACK (on_next_clicked), app));
  gtk_container_add (GTK_CONTAINER (buttons),
      button (GTK_STOCK_QUIT, "Quitter", G_CALLBACK (on_quit_clicked), app));
  gtk_box_pack_start (GTK_BOX (box), buttons, FALSE, FALSE, 0);

  gtk_container_add (GTK_CONTAINER (app->window), box);
  refresh_lists (app);
  return app->window;
}
