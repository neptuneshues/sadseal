// Hue Hetherington / Sad Seal / main.cpp
// What do you do when a bunch of seals are sad? Unsure.
#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "header.h"

// MACOS COMPILE + RUN COMMANDS (either work, second is more detailed)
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
 	
    //set window title
    al_set_window_title(display, "Sad Seal");

	// Initialize image add on
 	if (!al_init_image_addon()) {
    	error("Failed to initialize image add-on!");
    	return -1;
	}

    //install mouse functionality
    al_install_mouse();
    if (!al_install_mouse()) {
        error("Failed to install mouse.");
    }

    al_init_font_addon(); // initialize the font addon
    al_init_ttf_addon();// initialize the ttf (True Type Font) addon

    //load inter font
    ALLEGRO_FONT *inter1 = al_load_ttf_font("assets/font/inter/inter.ttf", (int)s(80), 0);
    if (!inter1){
        error("Could not load 'inter.ttf'.");
        return -1;
    }

    //load podkova font
    ALLEGRO_FONT *podkova1 = al_load_ttf_font("assets/font/podkova/podkova.ttf", (int)s(80), 0);
    if (!podkova1){
        error("Could not load 'podkova.ttf'.");
        return -1;
    }

    //defines the system mouse variable
    ALLEGRO_MOUSE_STATE mouse;

    // Create event queue and timer for FPS control
    ALLEGRO_EVENT_QUEUE *event_queue = al_create_event_queue();
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / 60.0);  // 60 FPS cap
    
    al_register_event_source(event_queue, al_get_mouse_event_source());
    al_register_event_source(event_queue, al_get_timer_event_source(timer));
    al_start_timer(timer);

    //****************DECLARATION OF VARIABLES NOT DECLARED IN GLOBALS.CPP********************** */
    //usually because said variable requires allegro functions
    
    //Scenes array. See header.h for more info.
    //please put non-global referenced sprites in order of visual heirarchy (background to foreground) -- ie do not put background (8) last
    //do not reference globals.
    Scene scenes[20] = {    
        {"Main", 1, 0, {}, {}, {8, 0, 1, 2, 18}, 5, "The main menu of the game. First to start."},
        {"Map", 1, 0, {}, {}, {8, 15, 16, 17}, 4, "The map of the campus that shows all playable scenes"},
        {"Busstop", 0, 2, {}, {{1146, 800}, {1698, 806}}, {8}, 1, "A TransLink busstop. 2 seals"},
        {"stupid test scene", 1, 0, {}, {}, {8, 9}, 2, "A scene for testing purposes."},
        {"Bus", 0, 5, {}, {{23, 859}, {499, 859}, {993, 859}, {1619, 871}, {2067, 871}}, {8}, 1, "A bus full of seals."},
        {"Lecture hall", 0, 6, {}, {{438, 218}, {1827, 218}, {116, 667}, {657, 667}, {1216, 667}, {1855, 667}}, {8}, 1, "A lecture hall with sad seal students."},
        {"Info", 1, 0, {}, {}, {8}, 1, "Info and how2"},
        {"Credits", 1, 0, {}, {}, {8}, 1, "Credits and thanks"}
    };

    //Sprites array. See header.h for more info.
    Sprite sprites[100] = {
        {"exit", 1, false, 0, false, 0, 1, 2, {al_load_bitmap("assets/sprites/sc0/button_exit/f1.png"), al_load_bitmap("assets/sprites/sc0/button_exit/f2.png")}, {{120, 1100}}, {{488, 105}}, false, false, {0}, false},
        {"info", 1, false, 0, false, 0, 1, 2, {al_load_bitmap("assets/sprites/sc0/button_info/f1.png"), al_load_bitmap("assets/sprites/sc0/button_info/f2.png")}, {{120, 800}}, {{488, 105}}, false, false, {0}, false},
        {"map", 1, false, 0, false, 0, 1, 2, {al_load_bitmap("assets/sprites/sc0/button_map/f1.png"), al_load_bitmap("assets/sprites/sc0/button_map/f2.png")}, {{120, 650}}, {{488, 105}}, false, false, {0}, false},
        {"wordmark", 3, true, 1, false, 0, 1, 1, {al_load_bitmap("assets/sprites/global/wordmark.png")}, {{0, 0}}, {{695, 302}}, false, false, {0}, true},
        {"seal", 2, true, 2, true, 0, 0, 2,{al_load_bitmap("assets/sprites/global/seal/f1.png"), al_load_bitmap("assets/sprites/global/seal/f2.png")}, {{0 ,0}}, {{433 ,378}}, false ,false ,{0}, false},
        {"yell", 1 ,true, 3, false ,0 , 1, 2, {al_load_bitmap("assets/sprites/global/button_yell/f1.png"), al_load_bitmap("assets/sprites/global/button_yell/f2.png")}, {{78 ,1276}} ,{{397 ,133}} ,false ,false,{0}, false},
        {"give", 1, true, 3, false, 0, 1, 2, {al_load_bitmap("assets/sprites/global/button_give/f1.png"), al_load_bitmap("assets/sprites/global/button_give/f2.png")}, {{534, 1276}}, {{397, 133}}, false, false, {0}, false},
        {"clicker", 3, false, 0, false, 0, 1, 4, {al_load_bitmap("assets/sprites/global/clicker/f1.png"), al_load_bitmap("assets/sprites/global/clicker/f2.png"), al_load_bitmap("assets/sprites/global/clicker/f3.png"), al_load_bitmap("assets/sprites/global/clicker/f4.png")}, {{0, 0}}, {{165, 165}, {130, 130}, {85, 85}, {50, 50}}, true, true, {0}, true}, // clicker acts very differently. its position is always equal to that of the mouse.
        {"bg", 3, false, 0, false, 0, 1, 8, {al_load_bitmap("assets/bg/sc0.png"), al_load_bitmap("assets/bg/sc1.png"), al_load_bitmap("assets/bg/sc2.png"), al_load_bitmap("assets/bg/sc3.png"), al_load_bitmap("assets/bg/sc4.png"), al_load_bitmap("assets/bg/sc5.png"), al_load_bitmap("assets/bg/sc6.png"), al_load_bitmap("assets/bg/sc7.png")}, {{0, 0}}, {{2500, 1500}}, false, false, {0}, true},
        {"multiple instance testing", 3, false, 0, false, 3, 2, 2, {al_load_bitmap("assets/other/block/f1.png"), al_load_bitmap("assets/other/block/f2.png")}, {{100, 100}, {400, 400}}, {{400, 400}, {400, 400}}, false, false, {0, 1}, false},
        {"back", 1, true, 3, false, 0, 1, 2, {al_load_bitmap("assets/sprites/global/button_back/f1.png"), al_load_bitmap("assets/sprites/global/button_back/f2.png")}, {{78, 78}}, {{185, 185}}, false, false, {0}, false},
        {"tools", 1, true, 3, false, 0, 4, 8, {al_load_bitmap("assets/sprites/global/button_tools/i0/f1.png"), al_load_bitmap("assets/sprites/global/button_tools/i0/f2.png"), al_load_bitmap("assets/sprites/global/button_tools/i1/f1.png"), al_load_bitmap("assets/sprites/global/button_tools/i1/f2.png"), al_load_bitmap("assets/sprites/global/button_tools/i2/f1.png"), al_load_bitmap("assets/sprites/global/button_tools/i2/f2.png"), al_load_bitmap("assets/sprites/global/button_tools/i3/f1.png"), al_load_bitmap("assets/sprites/global/button_tools/i3/f2.png")}, {{534, 1157}, {534, 1038}, {534, 919}, {534, 800}}, {{397, 95}, {397, 95}, {397, 95}, {397, 95}}, false, false, {0, 2, 4, 6}, false},
        {"tool note", 3, true, 3, false, 0, 1, 4, {al_load_bitmap("assets/sprites/global/tool_note/f1.png"), al_load_bitmap("assets/sprites/global/tool_note/f2.png"), al_load_bitmap("assets/sprites/global/tool_note/f3.png"), al_load_bitmap("assets/sprites/global/tool_note/f4.png")}, {{325, 0}}, {{152, 300}, {152, 300}, {152, 300}, {152, 300}}, false, false, {0}, true},
        {"happiness bar", 3, true, 2, false, 0, 0, 11, {al_load_bitmap("assets/sprites/global/happiness_bar/f0.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f1.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f2.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f3.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f4.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f5.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f6.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f7.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f8.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f9.png"), al_load_bitmap("assets/sprites/global/happiness_bar/f10.png")}, {0}, {{200, 40}}, false, false, {0}, true},
        {"seals cured text", 3, true, 3, false, 0, 1, 1, {al_load_bitmap("assets/sprites/global/seals_cured.png")}, {{1738, 1276}}, {{690, 133}}, false, false, {0}, true},
        {"map1", 1, false, 0, false, 1, 1, 2, {al_load_bitmap("assets/sprites/sc1/map1_button/f1.png"), al_load_bitmap("assets/sprites/sc1/map1_button/f2.png")}, {{250, 657}}, {{406, 185}}, false, false, {0}, false},
        {"map2", 1, false, 0, false, 1, 1, 2, {al_load_bitmap("assets/sprites/sc1/map2_button/f1.png"), al_load_bitmap("assets/sprites/sc1/map2_button/f2.png")}, {{1785, 181}}, {{406, 185}}, false, false, {0}, false},
        {"map3", 1, false, 0, false, 1, 1, 2, {al_load_bitmap("assets/sprites/sc1/map3_button/f1.png"), al_load_bitmap("assets/sprites/sc1/map3_button/f2.png")}, {{890, 1038}}, {{406, 185}}, false, false, {0}, false},
        {"credits", 1, false, 0, false, 0, 1, 2, {al_load_bitmap("assets/sprites/sc0/button_credits/f1.png"), al_load_bitmap("assets/sprites/sc0/button_credits/f2.png")}, {{120, 950}}, {{488, 105}}, false, false, {0}, false},
        //global variables (first boolean) do not generally use their positioning as they are usually called specially. ex, seals are called in own command and their positions are within scene array
    };

    //Text queue array. See header.h for more info.
    TextQueue textQ[100] {
        {true, 0, false, 1, 0, 150, {{2262, 1296}}, {255, 255, 255}, userStats.sealsCuredSTRING}
    };

    //************LOADING + DECLARING LOCAL VARIABLES BEFORE RUNNING PROGRAM***********

    //Load user stats
    loadStats(userStats);

    gameActive = true;

    //initialize main menu (sc0)
    calledScene = 0;

    //to detect clicks
    bool mouseWasDown = false;
    bool mouseClicked = false;

    //for hovering
    bool hovering = false;
    bool prevHovering = false;
    int hoverID = -1;
    int hoverIDinst = -1;
    int prevHoverID = -1;
    int prevHoverIDinst = -1;
    
    //for FPS
    bool redraw = true;

    //for sorted globals
    int sortedGlobals[MAXSPRITES];
    int numGlobals = 0; 

    //****************PRELIMINARY STEPS / STARTING UP********************* */

    printf("BEGINNING GAME: GAME VERSION %f - (%s)\n", gameVersion, gameVersionName);
    printf("User Statistics Loaded: Happiness %d, Seals Cured %d\n", userStats.happiness, userStats.sealsCured);

    //******************ACTIVE GAME********************* */

    while(gameActive) {

        ALLEGRO_EVENT ev;
        al_wait_for_event(event_queue, &ev);

        loadStats(userStats);
        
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

        //setting position of mouse cursor. sprite 7 serves as mouse.
        al_get_mouse_state(&mouse);
        sprites[7].pos[0].x = (int)mouse.x / SCREENSIZEMODIFIER;
        sprites[7].pos[0].y = (int)mouse.y / SCREENSIZEMODIFIER;

        //sort the globals. see functions.cpp for more info.
        sortGlobalsByHierarchy(sprites, sortedGlobals, numGlobals);
        
        //*****HOVERING****** */
        
        //setting up vars correctly
        prevHovering = hovering;
        prevHoverID = hoverID;  //save previous hover target before resetting
        prevHoverIDinst = hoverIDinst;
        hovering = false;
        hoverID = -1;
        hoverIDinst = -1;

        //always check hover state every run
        //P.S. non-global hover detection go first because they are always below globals.

        //HOVER: NON-GLOBAL SPRITES (referenced in scene array) (their hierarchy is their reference order)
        //checking for hover on a non-global sprite
        for (int i = 0; i < scenes[activeScene].numSprites; i++) {
            int id = scenes[activeScene].spriteRefs[i];
            if (sprites[id].active && /*(sprites[id].sceneIndex == activeScene || sprites[id].global == true) &&*/ !sprites[id].global && sprites[id].invisible == false) {
                for (int j = 0; j < sprites[id].numInstances; j++) {
                    //add condition for click
                    if (((sprites[7].pos[0].x > sprites[id].pos[j].x) && (sprites[7].pos[0].x < sprites[id].pos[j].x + sprites[id].wh[j].width)) && ((sprites[7].pos[0].y > sprites[id].pos[j].y) && (sprites[7].pos[0].y < sprites[id].pos[j].y + sprites[id].wh[j].height))) {
                        hovering = true;
                        hoverID = id;
                        hoverIDinst = j;
                        goto done_hovering;
                    }
                }
            }
        }

        //HOVER: GLOBAL SPRITES (their hierarchy is determined by sortedGlobals array)
        //checking for hover on a global sprite
        for (int i = numGlobals - 1; i >= 0; i--) {
            int id = sortedGlobals[i];
            if (sprites[id].active && sprites[id].invisible == false) {
                for (int j = 0; j < sprites[id].numInstances; j++) {
                    if (((sprites[7].pos[0].x > sprites[id].pos[j].x) && (sprites[7].pos[0].x < sprites[id].pos[j].x + sprites[id].wh[j].width)) && ((sprites[7].pos[0].y > sprites[id].pos[j].y) && (sprites[7].pos[0].y < sprites[id].pos[j].y + sprites[id].wh[j].height))) {
                        hovering = true;
                        hoverID = id;
                        hoverIDinst = j;
                        goto done_hovering; // why didn't we learn this function it is insanely gnarly and cool
                    }
                }
            }
        }
        done_hovering:

        //visual reactions

        // trigger visual reaction only when hovering is newly true OR target changed
        if (hovering && (!prevHovering || hoverID != prevHoverID || hoverIDinst != prevHoverIDinst)) {
            if (prevHovering && (hoverID != prevHoverID || hoverIDinst != prevHoverIDinst)) {
                visReact(sprites, prevHoverID, prevHoverIDinst, true);
            }
            visReact(sprites, hoverID, hoverIDinst, false);
        }

        // revert visual reaction when hovering has ended completely
        if (!hovering && prevHovering) {
            visReact(sprites, prevHoverID, prevHoverIDinst, true);
        }

        //**********CLICKING********** */

        //if the mouse was clicked this frame, and is hovering over a sprite, trigger its reaction
        if (mouseClicked) {
            if (hovering == true) {
                spriteReact(sprites, scenes, hoverID, hoverIDinst);
            }
            mouseClicked = false;
        }

        //************************** */
        
        // Always set redraw when we there is a new frame (every frame according to FPS)
        if (ev.type == ALLEGRO_EVENT_TIMER) {
            redraw = true;
        }

        //re-renders everything (only if new frame -- see above lines)
        if (redraw) {
            
            //sorting globals order by their heirarchy
            sortGlobalsByHierarchy(sprites, sortedGlobals, numGlobals);

            /*********DRAWINGS**************/

            //NON-GLOBALS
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

            //GLOBALS
            //active global sprites (by their heirarchy!)
            for (int i = 0; i < numGlobals; i++) {
                int spriteID = sortedGlobals[i];
                int numInstances = sprites[spriteID].numInstances;
                for (int j = 0; j < numInstances; j++) {
                    int frame = sprites[spriteID].frame[j];
                    if (scenes[activeScene].spriteRefs[j] == -1) {
                        error("Scene sprite indexed in scene array has no instances to print.");
                    }
                    al_draw_scaled_bitmap(sprites[spriteID].skin[frame], 0, 0, sprites[spriteID].wh[j].width, sprites[spriteID].wh[j].height, s(sprites[spriteID].pos[j].x), s(sprites[spriteID].pos[j].y), s(sprites[spriteID].wh[j].width), s(sprites[spriteID].wh[j].height), 0);
                }
            }

            //TEXT
            //text rendering (always on top, heirarchy wise)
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

            //*******LOGICS EACH FRAME******* */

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

            }

            //timed sprites (ticks down counter or else removes sprite if timer has expired)
            for (int i = 0; i < MAXSPRITES; i++) {
                if (sprites[i].timed && sprites[i].active) {
                    sprites[i].timer--;
                    if (sprites[i].timer == 0) {
                        sprites[i].active = false;
                    }
                }
            }

            //saves userstats. see functions.cpp for more info
            saveStats(userStats);

            al_flip_display();
            redraw = false;
        }
        
    }

    printf("game is ending! probably! definitely!\n");

    // ending certain vars
    al_destroy_timer(timer);
    al_destroy_event_queue(event_queue);
    al_destroy_display(display);

    printf("i hope you liked my game it took a long time to make\n");
    printf("%s", copyright);
    
    return 0;
}