#include <gtk/gtk.h>

#include "random_particles_form.h"
#include "identifier.h"

static struct inputs {
    GtkSpinButton* seed_input;
    GtkScale* max_position_input;
    GtkScale* min_position_input;
    GtkScale* max_velocity_input;
    GtkScale* min_velocity_input;
    GtkScale* max_mass_input;
    GtkScale* min_mass_input;
};

static struct inputs inputs;//TODO: Implement input collection

random_particles_form ui_random_init_form_init(
    GtkStack* navigation_stack,
    GtkBuilder* builder
) {
    return (random_particles_form) {
        .navigation_stack = navigation_stack,
        .builder = builder
    };
}

static void inline _set_up_binds(GtkBuilder* builder);
void _button_simulate_clicked(GtkButton* button, gpointer user_data);


void ui_random_init_form_set_visible(random_particles_form* dependency) {
    static GtkWidget* random_initialization_form_ui = nullptr;

    _set_up_binds(dependency->builder);
    if (random_initialization_form_ui == nullptr)
        random_initialization_form_ui = GTK_WIDGET(gtk_builder_get_object(dependency->builder, ID_RANDOM_PARTICLES_FORM_VIEW));
    gtk_stack_set_visible_child(dependency->navigation_stack, random_initialization_form_ui);
}

static void inline _set_up_binds(GtkBuilder* builder) {
    static bool not_binded = true;
    if (not_binded) {
        not_binded = false;
        inputs.seed_input = GTK_SPIN_BUTTON(gtk_builder_get_object(builder, ID_RANDOM_PARTICLES_FORM_SPIN_BUTTON_SEED));
        inputs.max_position_input = GTK_SCALE(gtk_builder_get_object(builder, ID_RANDOM_PARTICLES_FORM_SCALE_MAX_POSITION));
        inputs.min_position_input = GTK_SCALE(gtk_builder_get_object(builder, ID_RANDOM_PARTICLES_FORM_SCALE_MIN_POSITION));
        inputs.max_velocity_input = GTK_SCALE(gtk_builder_get_object(builder, ID_RANDOM_PARTICLES_FORM_SCALE_MAX_VELOCITY));
        inputs.min_velocity_input = GTK_SCALE(gtk_builder_get_object(builder, ID_RANDOM_PARTICLES_FORM_SCALE_MIN_VELOCITY));
        inputs.max_mass_input = GTK_SCALE(gtk_builder_get_object(builder, ID_RANDOM_PARTICLES_FORM_SCALE_MAX_MASS));
        inputs.min_mass_input = GTK_SCALE(gtk_builder_get_object(builder, ID_RANDOM_PARTICLES_FORM_SCALE_MIN_MASS));
    
        GtkButton* simulate_button = GTK_BUTTON(gtk_builder_get_object(builder, ID_RANDOM_PARTICLES_FORM_BUTTON_SIMULATE));
        g_signal_connect(simulate_button, "clicked", G_CALLBACK(_button_simulate_clicked), nullptr);
    }
}

void _button_simulate_clicked(GtkButton* button, gpointer user_data) {
    g_print("¡Empieza la simulación!\n");
}