#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include "interface.h"
#include "callbacks.h"

static GtkWidget *
get (App *app, const gchar *name)
{
  GtkWidget *widget = glade_xml_get_widget (app->xml, name);

  if (widget == NULL)
    g_error ("Widget « %s » absent du fichier Glade", name);
  return widget;
}

/* La liste de l'onglet Modifier a besoin d'un modèle et de ses colonnes. */
static void
setup_edit_list (GtkWidget *view)
{
  static const gchar *titles[] = { "Nom", "Prénom", "Spécialité" };
  GtkListStore *store = gtk_list_store_new (4, G_TYPE_UINT, G_TYPE_STRING,
                                            G_TYPE_STRING, G_TYPE_STRING);
  guint i;

  gtk_tree_view_set_model (GTK_TREE_VIEW (view), GTK_TREE_MODEL (store));
  g_object_unref (store);
  for (i = 0; i < G_N_ELEMENTS (titles); i++)
    gtk_tree_view_append_column (GTK_TREE_VIEW (view),
        gtk_tree_view_column_new_with_attributes (titles[i],
            gtk_cell_renderer_text_new (), "text", i + 1, NULL));
}

gboolean
interface_load (App *app, const gchar *glade_file)
{
  Form *a = &app->add, *e = &app->edit;
  guint i;

  app->xml = glade_xml_new (glade_file, NULL, NULL);
  if (app->xml == NULL)
    return FALSE;

  app->window = get (app, "Gestion Entraîneurs");
  app->notebook = get (app, "wnotebook1");

  a->nom = get (app, "wnomentry1");
  a->prenom = get (app, "wprenomentry1");
  a->jour = get (app, "wspinbutton1");
  a->mois = get (app, "wspinbutton2");
  a->annee = get (app, "wspinbutton3");
  a->telephone = get (app, "wnumentry1");
  a->adresse = get (app, "wadresseentry1");
  a->code_postal = get (app, "wcodebtn1");
  a->email = get (app, "wadressentry");
  a->specialite = get (app, "wcomboboxentry1");
  a->homme = get (app, "wradiobtn1");
  a->femme = get (app, "wradiobtn2");

  e->nom = get (app, "wentry9");
  e->prenom = get (app, "wentryprenom");
  e->jour = get (app, "wspinbutton8");
  e->mois = get (app, "wspinbutton9");
  e->annee = get (app, "wspinbutton10");
  e->telephone = get (app, "wentry10");
  e->adresse = get (app, "wentry11");
  e->code_postal = get (app, "wspinbutton11");
  e->email = get (app, "wentry12");
  e->specialite = get (app, "wcomboboxentry4");

  app->edit_notebook = get (app, "wnotebook3");
  app->edit_list = get (app, "wtreeview2");
  app->edit_query = get (app, "wentry8");
  setup_edit_list (app->edit_list);

  app->delete_list = get (app, "wclist1");
  app->delete_window = get (app, "suppression window");
  app->delete_yes = get (app, "Ouicheckboxw");
  app->delete_no = get (app, "Noncheckboxw");
  gtk_window_set_transient_for (GTK_WINDOW (app->delete_window),
                                GTK_WINDOW (app->window));
  gtk_window_set_modal (GTK_WINDOW (app->delete_window), TRUE);
  gtk_widget_hide (app->delete_window);

  app->search_tree = get (app, "wctree1");
  app->search_query = get (app, "wentry13");

  for (i = 0; i < 3; i++)
    {
      gtk_clist_set_column_width (GTK_CLIST (app->delete_list), i, 180);
      gtk_clist_set_column_width (GTK_CLIST (app->search_tree), i, 180);
    }

  /* Année affichée par défaut (libglade affiche la borne minimale). */
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (a->annee), 2000);
  gtk_spin_button_set_value (GTK_SPIN_BUTTON (e->annee), 2000);

  /* Les noms des fonctions sont déclarés dans le fichier Glade. */
  glade_xml_signal_autoconnect (app->xml);
  refresh_lists (app);
  return TRUE;
}
