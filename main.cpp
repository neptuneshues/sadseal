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

    //declaration of globals that require allegro functions
    Scene scenes[20] = {    
        {"Main", 1, 0, {}, {{1, 2}, {9, 12}, {19, 220}}, 0, al_load_bitmap("assets/bg/sc0.png"), {0, 1, 2}, "The main menu of the game. First to start."},
        {"Map", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc1.png"), {}, "The map of the campus that shows all playable scenes"},
        {"Busstop", 0, 2, {}, {}, 0, al_load_bitmap("assets/bg/sc2.png"), {}, "A TransLink busstop. 2 seals"},
        
    };

    Sprite sprites[100] = {
        {"credits", 1, false, false, 0, al_load_bitmap("assets/sprites/sc0/button_credits.png"), {120, 950}},
        {"info", 1, false, false, 0, al_load_bitmap("assets/sprites/sc0/button_info.png"), {120, 800}},
        {"map", 1, false, false, 0, al_load_bitmap("assets/sprites/sc0/button_map.png"), {120, 650}},
        {"wordmark", 3, true, false, NULL, al_load_bitmap("assets/sprites/global/wordmark.png"), {0, 0}},
        {"seal", 2, true, true, NULL, al_load_bitmap("assets/sprites/global/seal.png"), {0, 0}}
    };

    //beginning simulation
    printf("BEGINNING GAME: GAME VERSION %f - (%s)\n", gameVersion, gameVersionName);

    loadStats(userStats);
    printf("User Statistics Loaded: Happiness %d, Seals Cured %d\n", userStats.happiness, userStats.sealsCured);

    //initialize main menu (sc0)
    initScene(scenes, 0, sprites, activeScene);

    //wait for 20 seconds
    al_rest(20.0);

    // Free up memory taken by display.
    al_destroy_display(display);
    
    return 0;
}