//Hue Hetherington, Sad Seal Project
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
	display = al_create_display(s(DISPLAY_W), s(DISPLAY_H));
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
        {"Main", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc0.png"), {0, 1, 2}, "The main menu of the game. First to start.", 2500, 1500},
        {"Map", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc1.png"), {}, "The map of the campus that shows all playable scenes", 2500, 1500},
        {"Busstop", 0, 2, {}, {{s(1), s(2)}, {s(9), s(12)}, {s(19), s(220)}}, 0, al_load_bitmap("assets/bg/sc2.png"), {}, "A TransLink busstop. 2 seals", 2500, 1500}
        
    };

    Sprite sprites[100] = {
        {"credits", 1, false, false, 0, {al_load_bitmap("assets/sprites/sc0/button_credits.png")}, /*{s(120), s(950)}, s(408), s(105)}*/{120, 950}, {{488, 105}}, false},
        {"info", 1, false, false, 0, {al_load_bitmap("assets/sprites/sc0/button_info.png")}, /*{s(120), s(800)}, s(408), s(105)*/{120, 800}, {{488, 105}}, false},
        {"map", 1, false, false, 0, {al_load_bitmap("assets/sprites/sc0/button_map.png")}, /*{s(120), s(650)}, s(408), s(105)*/{120, 650}, {{488, 105}}, false},
        {"wordmark", 3, true, false, 0, {al_load_bitmap("assets/sprites/global/wordmark.png")}, /*{0, 0}, s(695), s(302)*/{0, 0}, {{695, 302}}, false},
        {"seal", 2, true, true, 0, {al_load_bitmap("assets/sprites/global/seal.png")}, /*{0, 0}, s(433), s(378)*/{0, 0}, {{433, 378}}, false},
        {"yell", 1, true, false, 0, {al_load_bitmap("assets/sprites/global/button_yell.png")}, {78, 1276}, {{397, 133}}, false},
        {"give", 1, true, false, 0, {al_load_bitmap("assets/sprites/global/button_give.png")}, {534, 1276}, {{397, 133}}, false},
        {"clicker", 3, true, false, 0, {al_load_bitmap("assets/sprites/global/clicker/frame1.png"), al_load_bitmap("assets/sprites/global/clicker/frame2.png"), al_load_bitmap("assets/sprites/global/clicker/frame3.png"), al_load_bitmap("assets/sprites/global/clicker/frame4.png")}, {0, 0}, {{165, 165}, {130, 130}, {85, 85}, {50, 50}}, true}

        //global variables (first boolean) do not generally use their positioning as they are usually called specially. ex, seals are called in own command and their positions are within scene array
    };

    //************************************* */

    printf("BEGINNING GAME: GAME VERSION %f - (%s)\n", gameVersion, gameVersionName);

    loadStats(userStats);
    printf("User Statistics Loaded: Happiness %d, Seals Cured %d\n", userStats.happiness, userStats.sealsCured);

    //initialize main menu (sc0)
    initScene(scenes, 2, sprites, activeScene);

    //wait for 20 seconds
    al_rest(20.0);

    // Free up memory taken by display.
    al_destroy_display(display);
    
    return 0;
}