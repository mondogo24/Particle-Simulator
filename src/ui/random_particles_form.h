#ifndef _UI_RANDOM_PARTICLES_FORM_H
#define _UI_RANDOM_PARTICLES_FORM_H
#include <gtk/gtk.h>

typedef struct {
    GtkStack* navigation_stack;
    GtkBuilder* builder;
} random_particles_form;

/*
Initialize all properties in object like typedef struct random_particles_form.
*/
random_particles_form ui_random_init_form_init(
    GtkStack* navigation_stack,
    GtkBuilder* builder
);

void ui_random_init_form_set_visible(random_particles_form* dependency);
#endif