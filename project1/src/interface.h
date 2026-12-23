/* Interface chargée depuis la maquette Glade (test1.glade). */
#ifndef INTERFACE_H
#define INTERFACE_H

#include <gtk/gtk.h>
#include <glade/glade.h>

/* Champs d'un formulaire d'entraîneur. */
typedef struct
{
  GtkWidget *nom, *prenom, *jour, *mois, *annee;
  GtkWidget *telephone, *adresse, *code_postal, *email, *specialite;
  GtkWidget *homme, *femme;      /* NULL dans l'onglet Modifier */
} Form;

typedef struct
{
  GladeXML *xml;
  GtkWidget *window, *notebook;

  Form add;

  Form edit;
  GtkWidget *edit_notebook, *edit_list, *edit_query;
  guint edit_id;                 /* 0 : aucun entraîneur chargé */

  GtkWidget *delete_list, *delete_window, *delete_yes, *delete_no;
  guint delete_id;

  GtkWidget *search_tree, *search_query;
} App;

/* Charge le fichier Glade et relie les signaux ; FALSE en cas d'échec. */
gboolean interface_load (App *app, const gchar *glade_file);

#endif
