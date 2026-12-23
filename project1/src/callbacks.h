/* Actions reliées aux signaux déclarés dans test1.glade. */
#ifndef CALLBACKS_H
#define CALLBACKS_H

#include "interface.h"

void refresh_lists (App *app);

void on_save_clicked (GtkWidget *widget, gpointer data);
void on_reset_clicked (GtkWidget *widget, gpointer data);
void on_add_cancel_clicked (GtkWidget *widget, gpointer data);
void on_edit_search_clicked (GtkWidget *widget, gpointer data);
void on_load_clicked (GtkWidget *widget, gpointer data);
void on_update_clicked (GtkWidget *widget, gpointer data);
void on_edit_cancel_clicked (GtkWidget *widget, gpointer data);
void on_delete_clicked (GtkWidget *widget, gpointer data);
void on_delete_close_clicked (GtkWidget *widget, gpointer data);
void on_search_clicked (GtkWidget *widget, gpointer data);
void on_previous_clicked (GtkWidget *widget, gpointer data);
void on_next_clicked (GtkWidget *widget, gpointer data);
void on_quit_clicked (GtkWidget *widget, gpointer data);
void on_delete_yes_toggled (GtkToggleButton *button, gpointer data);
void on_delete_no_toggled (GtkToggleButton *button, gpointer data);
gboolean on_delete_window_delete (GtkWidget *widget, GdkEvent *event,
                                  gpointer data);
void on_window_destroy (GtkWidget *widget, gpointer data);

#endif
