/* Gestion des entraîneurs d'une salle de sport (C / GTK+ 2). */
#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>

#include "interface.h"
#include "trainer.h"

#define DATA_FILE "entraineurs.txt"

App app_data;

int
main (int argc, char *argv[])
{
  const gchar *glade_file = "test1.glade";
  GError *error = NULL;

  gtk_set_locale ();
  gtk_init (&argc, &argv);

  /* Le fichier de données peut être donné en argument. */
  if (!trainers_load (argc > 1 ? argv[1] : DATA_FILE, &error))
    {
      GtkWidget *dialog = gtk_message_dialog_new (NULL, GTK_DIALOG_MODAL,
          GTK_MESSAGE_ERROR, GTK_BUTTONS_OK, "%s", error->message);

      gtk_dialog_run (GTK_DIALOG (dialog));
      gtk_widget_destroy (dialog);
      g_error_free (error);
      return 1;
    }

  /* Maquette du dossier courant, sinon celle du projet. */
  if (!g_file_test (glade_file, G_FILE_TEST_EXISTS))
    glade_file = GLADE_FILE;
  if (!interface_load (&app_data, glade_file))
    {
      g_printerr ("Impossible de charger %s\n", glade_file);
      return 1;
    }

  gtk_widget_show (app_data.window);
  gtk_main ();
  trainers_clear ();
  return 0;
}
