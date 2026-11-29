#include <gtk/gtk.h>
#include <adwaita.h>

#include "ui/identifier.h"
#include "ui/main_menu.h"
#include "ui/random_particles_form.h"

#define APPLICATION_ID nullptr

static GtkBuilder* builder;
static main_menu main_menu_obj;
static random_particles_form random_particles_form_obj;

static void activate(GtkApplication* app, gpointer user_data);
static inline GtkWindow* set_up_window(GtkApplication* app, GtkBuilder* builder);

int main (int argc, char** argv) {
    adw_init();
    GtkApplication* app = gtk_application_new(APPLICATION_ID, G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(app, "activate", G_CALLBACK(activate), nullptr);
    int status = g_application_run(G_APPLICATION (app), argc, argv);

    g_object_unref(app);
    g_object_unref(builder);

    return status;
}

static void activate(GtkApplication* app, gpointer user_data) {
    builder = gtk_builder_new_from_file(ID_MAIN_WINDOW_STACK);
    GtkWindow* window = set_up_window(app, builder);
    GtkStack* navigation_stack = GTK_STACK(gtk_builder_get_object(builder, ID_NAVIGATION_STACK));

    random_particles_form_obj = ui_random_init_form_init(
        navigation_stack,
        builder
    );
    main_menu_obj = ui_main_menu_init(
        navigation_stack,
        builder,
        window,
        &random_particles_form_obj
    );

    ui_main_menu_set_visible(&main_menu_obj);
    gtk_window_present(window);
}

static inline GtkWindow* set_up_window(GtkApplication* app, GtkBuilder* builder) {
    GtkWindow* window = GTK_WINDOW(gtk_builder_get_object(builder, ID_WINDOW));
    gtk_window_set_application(window, app);
    return window;
}