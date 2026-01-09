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

    /*
    al_hide_mouse_cursor(display);
    if (!al_hide_mouse_cursor(display)) {
        error("Failed to hide mouse cursor.");
    }
    */
 	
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

    ALLEGRO_FONT *inter1 = al_load_ttf_font("assets/font/inter/inter.ttf", 80, 0);
    if (!inter1){
        error("Could not load 'inter.ttf'.");
        return -1;
    }

    ALLEGRO_FONT *podkova1 = al_load_ttf_font("assets/font/podkova/podkova.ttf", 80, 0);
    if (!podkova1){
        error("Could not load 'podkova.ttf'.");
        return -1;
    }

    ALLEGRO_MOUSE_STATE mouse;

    // Create event queue and timer for FPS control
    ALLEGRO_EVENT_QUEUE *event_queue = al_create_event_queue();
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / 60.0);  // 60 FPS cap
    
    al_register_event_source(event_queue, al_get_mouse_event_source());
    al_register_event_source(event_queue, al_get_timer_event_source(timer));
    al_start_timer(timer);

    //************************************** */

    //declaration of globals that require allegro functions
    //please put list of sprites in order of visual heirarchy (background to foreground) -- ie do not put background (8) last
    Scene scenes[20] = {    
        {"Main", 1, 0, {}, {}, {8, 0, 1, 2}, 4, "The main menu of the game. First to start."},
        {"Map", 1, 0, {}, {}, {8}, 1, "The map of the campus that shows all playable scenes"},
        {"Busstop", 0, 2, {}, {{1146, 800}, {1698, 806}}, {8}, 1, "A TransLink busstop. 2 seals"},
        {"stupid test scene", 1, 0, {}, {}, {8, 9}, 2, "A scene for testing purposes."},
        {"Bus", 0, 5, {}, {{23, 859}, {499, 859}, {993, 859}, {1619, 871}, {2067, 871}}, {8}, 1, "A bus full of seals."}
    };

    Sprite sprites[100] = {
        {"exit", 1, false, 0, false, 0, 1, 1, {al_load_bitmap("assets/sprites/sc0/button_exit/f1.png"), al_load_bitmap("assets/sprites/sc0/button_exit/f2.png")}, {{120, 950}}, {{488, 105}}, false, false, {0}, false},
        {"info", 1, false, 0, false, 0, 1, 1, {al_load_bitmap("assets/sprites/sc0/button_info/f1.png"), al_load_bitmap("assets/sprites/sc0/button_info/f2.png")}, {{120, 800}}, {{488, 105}}, false, false, {0}, false},
        {"map", 1, false, 0, false, 0, 1, 1, {al_load_bitmap("assets/sprites/sc0/button_map/f1.png"), al_load_bitmap("assets/sprites/sc0/button_map/f2.png")}, {{120, 650}}, {{488, 105}}, false, false, {0}, false},
        {"wordmark", 3, true, 1, false, 0, 1, 1, {al_load_bitmap("assets/sprites/global/wordmark.png")}, {{0, 0}}, {{695, 302}}, false, false, {0}, true},
        {"seal", 2, true, 2, true, 0, 0, 2,{al_load_bitmap("assets/sprites/global/seal/f1.png"), al_load_bitmap("assets/sprites/global/seal/f2.png")}, {{0 ,0}}, {{433 ,378}}, false ,false ,{0}, false},
        {"yell", 1 ,true, 3, false ,0 , 1, 2, {al_load_bitmap("assets/sprites/global/button_yell/f1.png"), al_load_bitmap("assets/sprites/global/button_yell/f2.png")}, {{78 ,1276}} ,{{397 ,133}} ,false ,false,{0}, false},
        {"give", 1, true, 3, false, 0, 1, 2, {al_load_bitmap("assets/sprites/global/button_give/f1.png"), al_load_bitmap("assets/sprites/global/button_give/f2.png")}, {{534, 1276}}, {{397, 133}}, false, false, {0}, false},
        {"clicker", 3, false, 0, false, 0, 1, 4, {al_load_bitmap("assets/sprites/global/clicker/f1.png"), al_load_bitmap("assets/sprites/global/clicker/f2.png"), al_load_bitmap("assets/sprites/global/clicker/f3.png"), al_load_bitmap("assets/sprites/global/clicker/f4.png")}, {{0, 0}}, {{165, 165}, {130, 130}, {85, 85}, {50, 50}}, true, true, {0}, true}, // clicker acts very differently. its position is always equal to that of the mouse.
        {"bg", 3, false, 0, false, 0, 1, 4, {al_load_bitmap("assets/bg/sc0.png"), al_load_bitmap("assets/bg/sc1.png"), al_load_bitmap("assets/bg/sc2.png"), al_load_bitmap("assets/bg/sc3.png"), al_load_bitmap("assets/bg/sc4.png")}, {{0, 0}}, {{2500, 1500}}, false, false, {0}, true},
        {"multiple instance testing", 3, false, 0, false, 3, 2, 2, {al_load_bitmap("assets/other/block/f1.png"), al_load_bitmap("assets/other/block/f2.png")}, {{100, 100}, {400, 400}}, {{400, 400}, {400, 400}}, false, false, {0, 1}, false},
        {"back", 1, true, 3, false, 0, 1, 2, {al_load_bitmap("assets/sprites/global/button_back/f1.png"), al_load_bitmap("assets/sprites/global/button_back/f2.png")}, {{78, 78}}, {{185, 185}}, false, false, {0}, false},
        {"tools", 1, true, 3, false, 0, 4, 8, {al_load_bitmap("assets/sprites/global/button_tools/i0/f1.png"), al_load_bitmap("assets/sprites/global/button_tools/i0/f2.png"), al_load_bitmap("assets/sprites/global/button_tools/i1/f1.png"), al_load_bitmap("assets/sprites/global/button_tools/i1/f2.png"), al_load_bitmap("assets/sprites/global/button_tools/i2/f1.png"), al_load_bitmap("assets/sprites/global/button_tools/i2/f2.png"), al_load_bitmap("assets/sprites/global/button_tools/i3/f1.png"), al_load_bitmap("assets/sprites/global/button_tools/i3/f2.png")}, {{534, 1157}, {534, 1038}, {534, 919}, {534, 800}}, {{397, 95}, {397, 95}, {397, 95}, {397, 95}}, false, false, {0, 2, 4, 6}, false},
        {"tool note", 3, true, 3, false, 0, 1, 4, {al_load_bitmap("assets/sprites/global/tool_note/f1.png"), al_load_bitmap("assets/sprites/global/tool_note/f2.png"), al_load_bitmap("assets/sprites/global/tool_note/f3.png"), al_load_bitmap("assets/sprites/global/tool_note/f4.png")}, {{325, 0}}, {{152, 300}, {152, 300}, {152, 300}, {152, 300}}, false, false, {0}, true},
        {"happiness bar", 3, true, 2, false, 0, 0, 11, {al_load_bitmap("assets/sprites/global/happiness_bar/f0.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f1.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f2.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f3.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f4.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f5.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f6.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f7.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f8.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f9.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f10.png")}, {0}, {{200, 40}}, false, false, {0}, true},
        {"seals cured text", 3, true, 3, false, 0, 1, 1, {al_load_bitmap("assets/sprites/global/seals_cured.png")}, {{1738, 1276}}, {{690, 133}}, false, false, {0}, true}
        //global variables (first boolean) do not generally use their positioning as they are usually called specially. ex, seals are called in own command and their positions are within scene array
    };

    /* replace with sprites for repeated text, then just use this queue except put in variables. ie: "Seals cured" is a sprite, the number is a text piece.
    TextQueue textQ[100] {
        {true, 0, 0, printf("seals cured: %d", userStats.sealsCured)}
    };
    */

    loadStats(userStats);

    TextQueue textQ[100] {
        {true, 0, false, 1, 0, 150, {{2262, 1296}}, {255, 255, 255}, userStats.sealsCuredSTRING}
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

    bool hovering = false;
    bool prevHovering = false;
    int hoverID = -1;
    int hoverIDinst = -1;
    int prevHoverID = -1;
    int prevHoverIDinst = -1;
    bool redraw = true;

    // COLLECTION AND INDEXING OF GLOBALS' HEIRARCHY

    /*
    int arrayPos = 0;
    int tempGlobals[20];
    for (int i = 0; i < MAXSPRITES; i++) {
        if (sprites[i].global) {
            tempGlobals[arrayPos] = i;
            arrayPos++;
        }
    }

    int n = sizeof(tempGlobals);
    */

    //*************************************** */

    while(gameActive) {
        
        ALLEGRO_EVENT ev;
        al_wait_for_event(event_queue, &ev);

        loadStats(userStats);
        
        if (tempCounter > 9000) {
            gameActive = false;
        }
        
        //looking for scene change
        if (calledScene != activeScene) {
            initScene(scenes, calledScene, sprites, textQ, activeScene);
            redraw = true;
        }

        //events
        if (ev.type == ALLEGRO_EVENT_TIMER) {
            redraw = true;
        } else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
            if (ev.mouse.button & 1) {
                mouseClicked = true;
            }
        }

        //mouse cursor***********************************
        al_get_mouse_state(&mouse);
        sprites[7].pos[0].x = ((int)mouse.x / SCREENSIZEMODIFIER) - (sprites[7].wh[0].width / 2);
        sprites[7].pos[0].y = ((int)mouse.y / SCREENSIZEMODIFIER) - (sprites[7].wh[0].height / 2);

        prevHovering = hovering;
        prevHoverID = hoverID;  //save previous hover target before resetting
        prevHoverIDinst = hoverIDinst;
        hovering = false;
        hoverID = -1;
        hoverIDinst = -1;

        //always check hover state every frame
        for (int i = 0; i < MAXSPRITES; i++) {
            if (sprites[i].active && (sprites[i].sceneIndex == activeScene || sprites[i].global == true) && sprites[i].invisible == false) {
                for (int j = 0; j < sprites[i].numInstances; j++) {
                    //add condition for click
                    if (((sprites[7].pos[0].x > sprites[i].pos[j].x) && (sprites[7].pos[0].x < sprites[i].pos[j].x + sprites[i].wh[j].width)) && ((sprites[7].pos[0].y > sprites[i].pos[j].y) && (sprites[7].pos[0].y < sprites[i].pos[j].y + sprites[i].wh[j].height))) {
                        hovering = true;
                        hoverID = i;
                        hoverIDinst = j;
                        break;  // Stop checking once we find a hover target
                    }
                }
                if (hovering) break;  // Stop checking sprites once we find one
            }
        }

        // trigger visual reaction only when hovering is newly true
        if (hovering && !prevHovering) {
            visReact(sprites, hoverID, hoverIDinst, false);
        }

        // revert visual reaction when hovering has just ended
        if (!hovering && prevHovering) {
            visReact(sprites, prevHoverID, prevHoverIDinst, true);  // Use prevHoverID to revert the correct sprite
        }

        if (mouseClicked) {
            if (hovering == true) {
                spriteReact(sprites, scenes, hoverID, hoverIDinst);
            }
            mouseClicked = false;
        }
        
        // Always set redraw when we there is a new frame
        if (ev.type == ALLEGRO_EVENT_TIMER) {
            redraw = true;
        }

        //re-renders everything
        if (redraw) {
            
            /*DRAWINGS*/

            //sprites references in scene details
            //the heirarchy is determined by in what order sprites are referenced in scene info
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
                            error("Scene sprite indexed in scene array has no instances to print.");
                        }
                        al_draw_scaled_bitmap(sprites[spriteID].skin[frame], 0, 0, sprites[spriteID].wh[j].width, sprites[spriteID].wh[j].height, s(sprites[spriteID].pos[j].x), s(sprites[spriteID].pos[j].y), s(sprites[spriteID].wh[j].width), s(sprites[spriteID].wh[j].height), 0);
                    }
                }
            }

            //active global sprites (buttons first!)
            for (int i = 0; i < MAXSPRITES; i++) {
                if (sprites[i].global && sprites[i].active && sprites[i].type != 1) {
                    int spriteID = i;
                    int numInstances = sprites[spriteID].numInstances;
                    for (int j = 0; j < numInstances; j++) {
                        int frame = sprites[i].frame[j];
                        if (scenes[activeScene].spriteRefs[j] == -1) {
                            error("Scene sprite indexed in scene array has no instances to print.");
                        }
                        al_draw_scaled_bitmap(sprites[spriteID].skin[frame], 0, 0, sprites[spriteID].wh[j].width, sprites[spriteID].wh[j].height, s(sprites[spriteID].pos[j].x), s(sprites[spriteID].pos[j].y), s(sprites[spriteID].wh[j].width), s(sprites[spriteID].wh[j].height), 0);
                    }
                }
            }
            for (int i = 0; i < MAXSPRITES; i++) {
                if (sprites[i].global && sprites[i].active && sprites[i].type == 1) {
                    int spriteID = i;
                    int numInstances = sprites[spriteID].numInstances;
                    for (int j = 0; j < numInstances; j++) {
                        int frame = sprites[i].frame[j];
                        if (scenes[activeScene].spriteRefs[j] == -1) {
                            error("Scene sprite indexed in scene array has no instances to print.");
                        }
                        al_draw_scaled_bitmap(sprites[spriteID].skin[frame], 0, 0, sprites[spriteID].wh[j].width, sprites[spriteID].wh[j].height, s(sprites[spriteID].pos[j].x), s(sprites[spriteID].pos[j].y), s(sprites[spriteID].wh[j].width), s(sprites[spriteID].wh[j].height), 0);
                    }
                }
            }

            //text rendering (always top, heirarchy wise)
            for (int i = 0; i < 100; i++) {
                if (textQ[i].active) {
                    ALLEGRO_FONT *fontToUse;
                    if (textQ[i].font == 0) {
                        fontToUse = podkova1;
                    } else {
                        fontToUse = inter1;
                    }
                    al_draw_text(fontToUse, al_map_rgb(textQ[i].colour.r, textQ[i].colour.g, textQ[i].colour.b), s(textQ[i].pos[0].x), s(textQ[i].pos[0].y), 0, textQ[i].output);
                }
            }

            //playable scene logics
            if (scenes[activeScene].type == 0) {
                
                //updates tool notifier sprite's frame
                if (tool != -1) {
                    sprites[12].frame[0] = tool;
                    sprites[12].active = true;
                } else {
                    sprites[12].active = false;
                }

                //updates seal frame based on happiness
                for (int i = 0; i < scenes[activeScene].numSeals; i++) {
                    if (scenes[activeScene].seals[i].happiness >= 100) {
                        sprites[4].frame[i] = 1; //happy costume
                    } else {
                        sprites[4].frame[i] = 0; //sad costume
                    }
                }

                for (int i = 0; i < scenes[activeScene].numSeals; i++) {
                    if (scenes[activeScene].seals[i].happiness >= 0) {
                        sprites[13].frame[i] = scenes[activeScene].seals[i].happiness / 10;
                    }
                }
                
                //this cannot work because it resets at each scene change. must add 1 each time.
                /*
                int curedSeals = 0;
                for (int i = 0; i < scenes[activeScene].numSeals; i++) {
                    if (scenes[activeScene].seals[i].happiness >= 100) {
                        curedSeals++;
                    }
                }

                userStats.sealsCured = curedSeals;
                */

            }

            //timed sprites
            for (int i = 0; i < MAXSPRITES; i++) {
                if (sprites[i].timed && sprites[i].active) {
                    sprites[i].timer--;
                    if (sprites[i].timer == 0) {
                        sprites[i].active = false;
                    }
                }
            }

            //rendering of non-sprites, text (how 2 set up?)

            al_flip_display();
            redraw = false;
        }
        
        tempCounter++;
        saveStats(userStats);
        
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
    //al_rest(5.0);

    // ending vars
    al_destroy_timer(timer);
    al_destroy_event_queue(event_queue);
    al_destroy_display(display);
    
    return 0;
}