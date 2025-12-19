#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "header.h"
//All functions of project

//*********** FUNCTIONS ******************************

/*
//clear seals
void clearSeals(Seal seals[], int numSeals) {
    for (int i = 0; i < numSeals; i++) {
        seals[i] = {"", 0, 0, 0};
    }
}


//declare seals
void initSeals(Scene scenes[]) {
    clearSeals
    //Seal seals[scenes[i].numSeals];
    for (int i = 0; i < scenes[i].numSeals; i++) {
        seals[i] = {"SealName", 0, 100, 100}; // Initialize seals with default values
    }
    // Add more seals as needed
}

//how to deal with seals? maybe declare the struct array of seals, then just use them over and over?
//create NEW seals array for each scene! dont clear it. that way the healths will stay the same!
//that wont exactly work. put seals array within scenes struct.
*/

//SCENE/SEAL SETUP:
//- initialize a scene which has list of seals within its struct
//- use switch statement for different types of scenes
//- for playable scenes, populate with seals from that scene's seal array
//  - populating from seals should populate from the array, BUT should create new seals if the array is empty.
//  - the seal positions should be derived from the scene's preset positions for seals. (ie, if scene has 3 seals, there will be 3 instances of positons in the scene struct to use for seal placement)

void clear() {
    // Clear the screen
    al_clear_to_color(al_map_rgb(0, 0, 0));
}

int loadStats(UserStatistics &stats) {
    FILE *fptr;
    fptr = fopen("userStat.txt", "r");
    if (fptr == NULL) {
        error("Could not open userStat.txt to populate user statistics.");
        return -1; // Error opening file
    }
    fscanf(fptr, "Happiness: %d\nSealsCured: %d", &stats.happiness, &stats.sealsCured);
    fclose(fptr);
    return 0;
}

int saveStats(UserStatistics &stats) {
    FILE *fptr;
    fptr = fopen("userStat.txt", "w");
    if (fptr == NULL) {
        error("Could not open userStat.txt to save user statistics.");
        return -1; // Error opening file
    }
    fprintf(fptr, "Happiness: %d\nSealsCured: %d", stats.happiness, stats.sealsCured);
    fclose(fptr);
    return 0;
}

void initScene(Scene scenes[], int index, Sprite sprites[], int &activeScene) {
    clear();
    activeScene = index;
    switch (scenes[index].type) {
        case 0:
            // init seals etc
            al_draw_scaled_bitmap(scenes[index].bg, 0, 0, scenes[index].width, scenes[index].height, 0, 0, s(scenes[index].width), s(scenes[index].height), 0);
            initGlobalMenu(sprites);
            drawSeals(scenes, sprites, index);

            break;
        case 1:
            specialSceneSetup(scenes, index, sprites);
            break;
        case 2:
            // load whatever
            break;
        default:
            error("Unknown scene type.");
            break;
    }
    al_flip_display();  // Show the drawn content
}

void specialSceneSetup(Scene scenes[], int index, Sprite sprites[]) {
    switch (index) {
        case 0:
            // setup the main menu
            al_draw_scaled_bitmap(scenes[index].bg, 0, 0, scenes[index].width, scenes[index].height, 0, 0, s(scenes[index].width), s(scenes[index].height), 0);
            
            //al_draw_bitmap(scenes[index].bg, 0, 0, 0);
            
            //load sprites
            //al_draw_scaled_bitmap()
    
            al_draw_scaled_bitmap(sprites[2].skin[0], 0, 0, sprites[2].wh[0].width, sprites[2].wh[0].height, s(sprites[2].pos.x), s(sprites[2].pos.y), s(sprites[2].wh[0].width), s(sprites[2].wh[0].height), 0);
            al_draw_scaled_bitmap(sprites[1].skin[0], 0, 0, sprites[1].wh[0].width, sprites[1].wh[0].height, s(sprites[1].pos.x), s(sprites[1].pos.y), s(sprites[1].wh[0].width), s(sprites[1].wh[0].height), 0);
            al_draw_scaled_bitmap(sprites[0].skin[0], 0, 0, sprites[0].wh[0].width, sprites[0].wh[0].height, s(sprites[0].pos.x), s(sprites[0].pos.y), s(sprites[0].wh[0].width), s(sprites[0].wh[0].height), 0);


            //al_draw_scaled_bitmap(sprites[2].skin, 0, 0, 408, 105, s(120), s(650), s(408), s(105), 0);
            
            break;
        case 1:
            // setup the map
            al_draw_bitmap(scenes[index].bg, 0, 0, 0);
            
            break;
        default:
            error("Unknown special scene index.");
            break;
    }
}

void initGlobalMenu(Sprite sprites[]) {
    al_draw_scaled_bitmap(sprites[5].skin[0], 0, 0, sprites[5].wh[0].width, sprites[5].wh[0].height, s(sprites[5].pos.x), s(sprites[5].pos.y), s(sprites[5].wh[0].width), s(sprites[5].wh[0].height), 0);
    al_draw_scaled_bitmap(sprites[6].skin[0], 0, 0, sprites[6].wh[0].width, sprites[6].wh[0].height, s(sprites[6].pos.x), s(sprites[6].pos.y), s(sprites[6].wh[0].width), s(sprites[6].wh[0].height), 0);
}

void newSeals(/*char* sealNames[], */Scene scenes[], int sceneIndex) {
    //checking if there are already seals in the scene
    if (scenes[sceneIndex].seals[0].name[0] == '\0') {
        for (int i = 0; i < scenes[sceneIndex].numSeals; i++) {
            scenes[sceneIndex].seals[i].happiness = 100;
            strcpy(scenes[sceneIndex].seals[i].name, sealNames[rando(2)]);
        }
    } else {
        error("Scene already has seals assigned.");
    }
}

void drawSeals(Scene scenes[], Sprite sprites[], int sceneIndex) {
    
    //if (scenes[sceneIndex].seals[0].name[0] == '\0') {
    //    newSeals(/*(char**)sealNames, */scenes, sceneIndex);
    //}
    for (int i = 0; i < scenes[sceneIndex].numSeals; i++) {
        al_draw_scaled_bitmap(sprites[4].skin[0], 0, 0, sprites[4].wh[0].width, sprites[4].wh[0].height, s(scenes[sceneIndex].sealPositions[i].x), s(scenes[sceneIndex].sealPositions[i].y), s(sprites[4].wh[0].width), s(sprites[4].wh[0].height), 0);
    }
}

//void (load) gameUI()
// for reg playable scenes

int rando(int index) {
    return rand() % index;
}

void error(const char msg[]) {
    printf("ERROR: %s\n", msg);
}

/*void loadBitmaps() {
    //load all bitmap arrays for the al_load_bitmap function
    //load backgrounds in one array, use those background variables for paths in scenes struct array
    ALLEGRO_BITMAP *scBGs[20] = {
        al_load_bitmap("assets/bg/sc0.png"),
        al_load_bitmap("assets/bg/sc1.png"),
        al_load_bitmap("assets/bg/sc2.png"),
        // add
    };
    ALLEGRO_BITMAP *sprites[20] = {
        al_load_bitmap("assets/sprites/sc0/button_map.png"),
        al_load_bitmap("assets/sprites/sc0/button_info.png"),
        // add
    };
}
*/

float s(int x) {
    return x * SCREENSIZEMODIFIER;
}