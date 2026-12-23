/* Actions des boutons. */
#ifndef CALLBACKS_H
#define CALLBACKS_H

#include "interface.h"

void refresh_lists (App *app);

void on_save_clicked        (GtkWidget *widget, App *app);
void on_reset_clicked       (GtkWidget *widget, App *app);
void on_add_cancel_clicked  (GtkWidget *widget, App *app);

void on_edit_search_clicked (GtkWidget *widget, App *app);
void on_load_clicked        (GtkWidget *widget, App *app);
void on_edit_row_activated  (GtkTreeView *view, GtkTreePath *path,
                             GtkTreeViewColumn *column, App *app);
void on_update_clicked      (GtkWidget *widget, App *app);
void on_edit_cancel_clicked (GtkWidget *widget, App *app);

void on_delete_clicked      (GtkWidget *widget, App *app);
void on_search_clicked      (GtkWidget *widget, App *app);

void on_previous_clicked    (GtkWidget *widget, App *app);
void on_next_clicked        (GtkWidget *widget, App *app);
void on_quit_clicked        (GtkWidget *widget, App *app);

#endif
