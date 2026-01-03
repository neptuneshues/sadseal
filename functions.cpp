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

//rewrite to configure show/hide values for sprites instead of drawing them
void initScene(Scene scenes[], int index, Sprite sprites[], int &activeScene) {
    clear();
    //printf("DEBUG: initScene called with index=%d, scene name='%s'\n", index, scenes[index].name);
    switch (scenes[index].type) {
        case 0: // playable scene

            sprites[8].active = true;
            sprites[8].frame[0] = index;
            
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
    activeScene = index;
    al_flip_display(); 
}

void specialSceneSetup(Scene scenes[], int index, Sprite sprites[]) {
    printf("DEBUG: specialSceneSetup called for index=%d, name='%s'\n", index, scenes[index].name);
    switch (index) {
        case 0:
            sprites[8].active = true;
            sprites[8].frame[0] = index;
            sprites[2].active = true;
            sprites[1].active = true;
            sprites[0].active = true;
            break;
        case 1:
            // setup the map
            printf("DEBUG: setting bg sprite frame to %d for map\n", index);
            sprites[8].active = true;
            sprites[8].frame[0] = index;
            sprites[0].active = true;
            //sprite[spritesformap].active = true;
            break;
        case 3:
            printf("DEBUG: setting bg sprite frame to %d for map\n", index);
            sprites[8].active = true;
            sprites[8].frame[0] = index;
            sprites[9].active = true;
            break;
        default:
            error("Unknown special scene index.");
            break;
    }
}

void initGlobalMenu(Sprite sprites[]) {
    sprites[5].active = true;
    sprites[6].active = true;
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

//this functions only sets up seals. it does not actually use any al_draw functions.
void drawSeals(Scene scenes[], Sprite sprites[], int sceneIndex) {
    if (scenes[sceneIndex].seals[0].name[0] == '\0') {
        newSeals(scenes, sceneIndex);
    }
    for (int i = 0; i < scenes[sceneIndex].numSeals; i++) {
        //setup seal sprites
        sprites[4].active = true;
        sprites[4].numInstances = scenes[sceneIndex].numSeals;
        sprites[4].pos[i] = scenes[sceneIndex].sealPositions[i];
        sprites[4].wh[i] = sprites[4].wh[0]; //duplicating reg. size
        sprites[4].frame[i] = 0; //default costume
        // ADD MORE LOGIC ------------------------------------------------
        //al_draw_scaled_bitmap(sprites[4].skin[0], 0, 0, sprites[4].wh[0].width, sprites[4].wh[0].height, s(scenes[sceneIndex].sealPositions[i].x), s(scenes[sceneIndex].sealPositions[i].y), s(sprites[4].wh[0].width), s(sprites[4].wh[0].height), 0);
    }
}

void visReact(Sprite sprites[], int spriteIndex, bool reverse) {
    if (!reverse) {
        switch (sprites[spriteIndex].type) {
            //button
            case 1: if (sprites[spriteIndex].skin[1] != NULL) {
                        sprites[spriteIndex].frame[0] = 1;
                    } else {
                        error("No second skin for button upon hover.");
                    }
                    break;
            default: error("Unknown sprite type for visual reaction upon hover.");
                    break;
        }
    } else {
        switch (sprites[spriteIndex].type) {
            //button
            case 1: sprites[spriteIndex].frame[0] = 0;
                    break;
        }
    }
}

void spriteReact(Sprite sprites[], int spriteIndex, int spriteInstance) {
    //generally provide format for different sprites, perhaps, or just do a giant switch statement.
    switch (spriteIndex) {
        case 0: calledScene = 3;
            break;
        case 1: calledScene = 3;
            break;
        case 2: calledScene = 3;
            break;
        case 9: if (spriteInstance == 0){
                    calledScene = 0;
                } else {
                    for (int i = 0; i < 100; i++) {
                        printf("I HATE FASCISTS!");
                    }
                }
            break;
        default: error("Unknown sprite index or no available reaction upon spriteReact.");
            break;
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

void debug(const char msg[]) {
    printf("DEBUG: %s\n", msg);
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