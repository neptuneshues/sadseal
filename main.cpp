#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "header.h"

// clang++ *.cpp -o ./target/main $(pkg-config allegro-5 allegro_main-5 allegro_font-5 allegro_primitives-5 allegro_image-5 allegro_ttf-5 --libs --cflags); ./target/main
// clang++ -g -fsanitize=address,undefined -fno-omit-frame-pointer *.cpp $(pkg-config --cflags --libs allegro-5 allegro_main-5 allegro_font-5 allegro_primitives-5 allegro_image-5 allegro_ttf-5) -o ./target/main && ./target/main

int main(int argc, char *argv[]) { 
    
    ALLEGRO_DISPLAY *display = nullptr;

	// Initialize Allegro
	al_init();
    if (!al_init()) {
    	error("Failed to initialize Allegro!");
    	return -1;
    }

	// Initialize display
	display = al_create_display(DISPLAY_W, DISPLAY_H);
	if (!display) {
    	error("Failed to create display!");
       	return -1;
	}
 	
    //set window title
    al_set_window_title(display, "Sad Seal");

	// Initialize image add on
 	if (!al_init_image_addon()) {
    	error("Failed to initialize image add-on!");
    	return -1;
	}

    //************************************** */

    //declaration of certain globals
    Scene scenes[20] = {    
    {"Main", 1, 0, {}, {{1, 2}, {9, 12}, {19, 220}}, 0, al_load_bitmap("assets/bg/sc0.png"), "The main menu of the game. First to start."},
    {"Map", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc1.png"), "The map of the campus that shows all playable scenes"},
    {"Busstop", 0, 2, {}, {}, 0, al_load_bitmap("assets/bg/sc2.png"), "A TransLink busstop. 2 seals"},

    // Add more scenes as needed
    };
    
    printf("BEGINNING GAME: GAME VERSION %f - (%s)\n", gameVersion, gameVersionName);

    loadStats(userStats);
    printf("User Statistics Loaded: Happiness %d, Seals Cured %d\n", userStats.happiness, userStats.sealsCured);

    //init main scene
    initScene(scenes, 0, activeScene);

    al_draw_bitmap(al_load_bitmap("assets/sprites/sc0/button_map.png"), 50, 50, 0);
    if (!al_load_bitmap("assets/sprites/sc0/button_map.png")) {
        error("Failed to load button bitmap!");
    }

    //wait for 20 seconds.
    al_rest(20.0);

    // Free up memory taken by display.
    al_destroy_display(display);
    
    return 0;
}