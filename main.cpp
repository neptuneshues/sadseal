#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "header.h"

// clang++ *.cpp -o ./target/main $(pkg-config allegro-5 allegro_main-5 allegro_font-5 allegro_primitives-5 allegro_image-5 allegro_ttf-5 --libs --cflags); ./target/main

int main(int argc, char *argv[]) { 

    activeScene = 0;

    printf("BEGINNING GAME: GAME VERSION %f - (%s)\n", gameVersion, gameVersionName);
    
    ALLEGRO_DISPLAY *display = nullptr;

	// Initialize Allegro
	al_init();

	// Initialize display
	display = al_create_display(SIZE_W, SIZE_H);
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

    Scene scenes[20] = {
    {"Main", 1, 0, {}, {{1, 2}, {9, 12}, {19, 220}}, 0, al_load_bitmap("assets/bg/sc0.png"), "The main menu of the game. First to start."},
    {"Map", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc1.png"), "The map of the campus that shows all playable scenes"},
    {"Busstop", 0, 2, {}, {}, 0, al_load_bitmap("assets/bg/sc2.png"), "A TransLink busstop. 2 seals"},

    // Add more scenes as needed
    };
    
    loadStats(userStats);

    //init main scene
    initScene(scenes, 0);

    
    return 0;
}