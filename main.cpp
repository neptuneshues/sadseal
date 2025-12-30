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

    al_hide_mouse_cursor(display);
    if (!al_hide_mouse_cursor(display)) {
        error("Failed to hide mouse cursor.");
    }
 	
    //set window title
    al_set_window_title(display, "Sad Seal");

	// Initialize image add on
 	if (!al_init_image_addon()) {
    	error("Failed to initialize image add-on!");
    	return -1;
	}

    al_install_mouse();
    if (!al_install_mouse()) {
        error("Failed to install mouse.");
    }

    al_init_font_addon(); // initialize the font addon
    al_init_ttf_addon();// initialize the ttf (True Type Font) addon

    ALLEGRO_FONT *inter = al_load_ttf_font("assets/font/inter/inter.ttf", 36, 0);
    if (!inter){
        error("Could not load 'inter.ttf'.");
        return -1;
    }

    ALLEGRO_FONT *podkova = al_load_ttf_font("assets/font/podkova/podkova.ttf", 36, 0);
    if (!podkova){
        error("Could not load 'podkova.ttf'.");
        return -1;
    }

    ALLEGRO_MOUSE_STATE mouse;

    //************************************** */

    //declaration of globals that require allegro functions
    //please put list of sprites in order of visual heirarchy (background to foreground) -- ie do not put background (8) last
    Scene scenes[20] = {    
        {"Main", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc0.png"), {8, 0, 1, 2}, 4, "The main menu of the game. First to start.", 2500, 1500},
        {"Map", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc1.png"), {8}, 1, "The map of the campus that shows all playable scenes", 2500, 1500},
        {"Busstop", 0, 2, {}, {{1146, 800}, {1698, 806}}, 0, al_load_bitmap("assets/bg/sc2.png"), {8}, 1, "A TransLink busstop. 2 seals", 2500, 1500},
        {"stupid test scene", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc3.png"), {8, 9}, 2, "A scene for testing purposes.", 2500, 1500}
    };

    Sprite sprites[100] = {
        {"credits", 1, false, false, 0, 1, 1, {al_load_bitmap("assets/sprites/sc0/button_credits.png")}, {{120, 950}}, {{488, 105}}, false, false, {0}},
        {"info", 1, false, false, 0, 1, 1, {al_load_bitmap("assets/sprites/sc0/button_info.png")}, {{120, 800}}, {{488, 105}}, false, false, {0}},
        {"map", 1, false, false, 0, 1, 1, {al_load_bitmap("assets/sprites/sc0/button_map.png")}, {{120, 650}}, {{488, 105}}, false, false, {0}},
        {"wordmark", 3, true, false, 0, 1, 1, {al_load_bitmap("assets/sprites/global/wordmark.png")}, {{0, 0}}, {{695, 302}}, false, false},
        {"seal", 2, true, true, 0, 0, 2,{al_load_bitmap("assets/sprites/global/seal/f1.png"), al_load_bitmap("assets/sprites/global/seal/f2.png")}, {{0 ,0}}, {{433 ,378}}, false ,false ,{0}},
        {"yell", 1 ,true ,false ,0 , 1, 2, {al_load_bitmap("assets/sprites/global/button_yell/f1.png"), al_load_bitmap("assets/sprites/global/button_yell/f2.png")}, {{78 ,1276}} ,{{397 ,133}} ,false ,false,{0}},
        {"give", 1, true, false, 0, 1, 2, {al_load_bitmap("assets/sprites/global/button_give/f1.png"), al_load_bitmap("assets/sprites/global/button_give/f2.png")}, {{534, 1276}}, {{397, 133}}, false, false, {0}},
        {"clicker", 3, true, false, 0, 1, 4, {al_load_bitmap("assets/sprites/global/clicker/f1.png"), al_load_bitmap("assets/sprites/global/clicker/f2.png"), al_load_bitmap("assets/sprites/global/clicker/f3.png"), al_load_bitmap("assets/sprites/global/clicker/f4.png")}, {{0, 0}}, {{165, 165}, {130, 130}, {85, 85}, {50, 50}}, true, true, {0}}, // clicker acts very differently. its position is always equal to that of the mouse.
        {"bg", 3, false, false, 0, 1, 4, {al_load_bitmap("assets/bg/sc0.png"), al_load_bitmap("assets/bg/sc1.png"), al_load_bitmap("assets/bg/sc2.png"), al_load_bitmap("assets/bg/sc3.png")}, {{0, 0}}, {{2500, 1500}}, false, false, {0}},
        {"multiple instance testing", 3, false, false, 3, 2, 2, {al_load_bitmap("assets/other/block/f1.png"), al_load_bitmap("assets/other/block/f2.png")}, {{100, 100}, {400, 400}}, {{400, 400}, {400, 400}}, false, false, {0, 1}}
        //global variables (first boolean) do not generally use their positioning as they are usually called specially. ex, seals are called in own command and their positions are within scene array
    };

    // add "invisible" boolean for cursor

    //************************************* */

    printf("BEGINNING GAME: GAME VERSION %f - (%s)\n", gameVersion, gameVersionName);

    loadStats(userStats);
    printf("User Statistics Loaded: Happiness %d, Seals Cured %d\n", userStats.happiness, userStats.sealsCured);

    gameActive = true;

    //initialize main menu (sc0)
    calledScene = 2;

    int tempCounter = 0;

    bool mouseWasDown = false;
    bool mouseClicked = false;

    bool hovering;
    int hoverID;

    while(gameActive) {
        if (tempCounter > 1500) {
            gameActive = false;
        }
        
        //looking for variable changes
        if (calledScene != activeScene) {
            initScene(scenes, calledScene, sprites, activeScene);
        }

        /*
        - gathers data from scene, number of sprites and their references
        - checks if sprites are active
        - checks for # of instances and frame #
        - prints*/

        //mouse cursor***********************************

        al_get_mouse_state(&mouse);
        sprites[7].pos[0].x = ((int)mouse.x / SCREENSIZEMODIFIER) - (sprites[7].wh[0].width / 2);
        sprites[7].pos[0].y = ((int)mouse.y / SCREENSIZEMODIFIER) - (sprites[7].wh[0].height / 2);
        printf("DEBUG: Mouse position at (%.2f, %.2f)\n", sprites[7].pos[0].x, sprites[7].pos[0].y);

        bool mouseDown = mouse.buttons & 1;   // left mouse button
        if (mouseDown && mouseDown && !mouseWasDown) {
            mouseClicked = true;
        }

        if (mouseClicked) {
            if (hovering) {
                //reaction with hoverID
            }
        }

        for (int i = 0; i < 100; i++) {
            if (sprites[i].active && (sprites[i].sceneIndex == activeScene || sprites[i].global == true)) {
                for (int j = 0; j < sprites[j].numInstances; j++) {
                    //add condition for click
                    if (((sprites[7].pos[0].x > sprites[i].pos[j].x) && (sprites[7].pos[0].x < sprites[i].pos[j].x + sprites[i].wh[j].width)) && ((sprites[7].pos[0].y > sprites[i].pos[j].y) && (sprites[7].pos[0].y < sprites[i].pos[j].y + sprites[i].wh[j].height))) {
                        hovering = true;
                        hoverID = i;
                        printf("HIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIHHIHIHIHIHIHIHIHIHIH");
                        sprites[4].active = true;
                        //visReact(sprites, i);
                        //cannot use hover, too complicateed. only darken upon click.
                        //what would vis react even do im crine
                        // must add heirarchy, to decide who gets the appreciation if there are overlapping sprites
                    } else {
                        hovering = false;
                        hoverID = NULL;
                    }
                }
            } else {
                hovering = false;
                hoverID = NULL;
            }
        }

        /************************************************************ */

        //sprites references in scene details
        for (int i = 0; i < scenes[activeScene].numSprites; i++) {
            int spriteID;
            int frame;
            int numInstances;
            if (sprites[scenes[activeScene].spriteRefs[i]].active) {
                spriteID = scenes[activeScene].spriteRefs[i];
                numInstances = sprites[spriteID].numInstances;
                for (int j = 0; j < numInstances; j++) {
                    frame = sprites[spriteID].frame[j];
                    if (scenes[activeScene].spriteRefs[j] == -1) {
                        printf("%d:", j);
                        error("Scene sprite indexed in scene array has no instances to print.");
                    }
                    printf("DEBUG: Drawing sprite '%s' (ID %d), instance %d at position (%.2f, %.2f) with size (%d x %d) using frame %d\n", sprites[spriteID].nickname, spriteID, j, sprites[spriteID].pos[j].x, sprites[spriteID].pos[j].y, sprites[spriteID].wh[j].width, sprites[spriteID].wh[j].height, frame);
                    al_draw_scaled_bitmap(sprites[spriteID].skin[frame], 0, 0, sprites[spriteID].wh[j].width, sprites[spriteID].wh[j].height, s(sprites[spriteID].pos[j].x), s(sprites[spriteID].pos[j].y), s(sprites[spriteID].wh[j].width), s(sprites[spriteID].wh[j].height), 0);
                }
            } else {
                debug("Scene sprite indexed in scene array not considered \"active\" within sprite array.");
            }
        }

        //active global sprites
        for (int i = 0; i < 100; i++) {
            if (sprites[i].global && sprites[i].active) {
                int spriteID = i;
                int numInstances = sprites[spriteID].numInstances;
                for (int j = 0; j < numInstances; j++) {
                    int frame = sprites[i].frame[j];
                    if (scenes[activeScene].spriteRefs[j] == -1) {
                        printf("%d:", j);
                        error("Scene sprite indexed in scene array has no instances to print.");
                    }
                    printf("DEBUG: Drawing sprite '%s' (ID %d), instance %d at position (%.2f, %.2f) with size (%d x %d) using frame %d\n", sprites[spriteID].nickname, spriteID, j, sprites[spriteID].pos[j].x, sprites[spriteID].pos[j].y, sprites[spriteID].wh[j].width, sprites[spriteID].wh[j].height, frame);
                    al_draw_scaled_bitmap(sprites[spriteID].skin[frame], 0, 0, sprites[spriteID].wh[j].width, sprites[spriteID].wh[j].height, s(sprites[spriteID].pos[j].x), s(sprites[spriteID].pos[j].y), s(sprites[spriteID].wh[j].width), s(sprites[spriteID].wh[j].height), 0);
                }
            }
        }

        //rendering of non-sprites, text (how 2 set up?)

        al_flip_display();
        //if has collective global sprites (add boolean), then print

        mouseWasDown = mouseDown;

        tempCounter++;
        
        //game loop placeholder
        //what even happens in the game loop???
        //- input handling
        //- scene updating
        //- rendering
    }

    //planning:
    /* while loop will run continously, look for certain triggers such as:
    var changes: if calledScene changes, then initScene is called on.
    mouse: if the mouse is clicked down, it will trigger mouse cursor but also a collective sprite-clicked function, that selects based on the hitbox what sprite is being clicked and then perform specific code for that button. possibly could have collective "button" code. or not.
    -- then always update certain vars such as userStats. */

    printf("game is ending! probably!");

    //wait for 20 seconds
    al_rest(5.0);

    // Free up memory taken by display.
    al_destroy_display(display);
    
    return 0;
}