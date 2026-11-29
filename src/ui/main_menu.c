#include "main_menu.h"
#include "random_particles_form.h"
#include "identifier.h"

main_menu ui_main_menu_init(
    GtkStack* navigation_stack,
    GtkBuilder* builder,
    GtkWindow* window,
    random_particles_form* random_particles_form
) {
    return (main_menu) {
        .navigation_stack = navigation_stack,
        .builder = builder,
        .window = window,
        .random_particles_form = random_particles_form
    };
}

static inline void _set_up_binds(GtkBuilder* builder, GtkWindow* window, random_particles_form* random_particles_form);
void _button_start_random_simulation_clicked(GtkButton* button, gpointer random_particles_form_obj);

void ui_main_menu_set_visible(main_menu* dependency) {
    static GtkWidget* main_menu_ui = nullptr;

    _set_up_binds(dependency->builder, dependency->window, dependency->random_particles_form);
    if (main_menu_ui == nullptr)
        main_menu_ui = GTK_WIDGET(gtk_builder_get_object(dependency->builder, ID_VIEW_MAIN_MENU));
    gtk_stack_set_visible_child(dependency->navigation_stack, main_menu_ui);
}

static inline void _set_up_binds(GtkBuilder* builder, GtkWindow* window, random_particles_form* random_particles_form) {
    static bool not_binded = true;
    if (not_binded) {
        not_binded = false;
        GtkButton* random_initialization = GTK_BUTTON(gtk_builder_get_object(builder, ID_MAIN_MENU_BUTTON_RANDOM_INITIALIZATION));
        GtkButton* quit_button = GTK_BUTTON(gtk_builder_get_object(builder, ID_MAIN_MENU_BUTTON_QUIT));
        g_signal_connect(random_initialization, "clicked", G_CALLBACK(_button_start_random_simulation_clicked), random_particles_form);
        g_signal_connect_swapped(quit_button, "clicked", G_CALLBACK(gtk_window_destroy), window);
    }
}

void _button_start_random_simulation_clicked(GtkButton* button, gpointer random_particles_form_obj) {
    ui_random_init_form_set_visible((random_particles_form*) random_particles_form_obj);
}