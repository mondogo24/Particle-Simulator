#ifndef _UI_MAIN_MENU_H
#define _UI_MAIN_MENU_H
#include <gtk/gtk.h>

#include "random_particles_form.h"

typedef struct {
    GtkStack* navigation_stack;
    GtkBuilder* builder;
    GtkWindow* window;
    random_particles_form* random_particles_form;
} main_menu;

/*
Initialize all properties in object like typedef struct main_menu.
*/
main_menu ui_main_menu_init(
    GtkStack* navigation_stack,
    GtkBuilder* builder,
    GtkWindow* window,
    random_particles_form* random_particles_form
);

void ui_main_menu_set_visible(main_menu* dependency);
#endif