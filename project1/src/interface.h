/* Construction de la fenêtre (d'après la maquette test1.glade). */
#ifndef INTERFACE_H
#define INTERFACE_H

#include <gtk/gtk.h>

/* Champs d'un formulaire d'entraîneur. */
typedef struct
{
  GtkWidget *nom, *prenom, *jour, *mois, *annee;
  GtkWidget *telephone, *adresse, *code_postal, *email;
  GtkWidget *specialite, *homme, *femme;
} Form;

/* Colonnes des listes. */
enum
{
  COL_ID, COL_NOM, COL_PRENOM, COL_SPECIALITE, COL_DATE,
  COL_TELEPHONE, COL_ADRESSE, COL_EMAIL, N_COLS
};

typedef struct
{
  GtkWidget *window, *notebook;

  Form add;

  Form edit;
  GtkWidget *edit_list, *edit_query;
  guint edit_id;                 /* 0 : aucun entraîneur chargé */

  GtkWidget *delete_list;

  GtkWidget *search_list, *search_query, *search_status;
} App;

GtkWidget *create_main_window (App *app);

#endif
