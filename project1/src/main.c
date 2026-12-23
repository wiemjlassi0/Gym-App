/* Gestion des entraîneurs d'une salle de sport (C / GTK+ 2). */
#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>

#include "interface.h"
#include "trainer.h"

#define DATA_FILE "entraineurs.txt"

int
main (int argc, char *argv[])
{
  static App app;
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

  gtk_widget_show_all (create_main_window (&app));
  gtk_main ();
  trainers_clear ();
  return 0;
}
