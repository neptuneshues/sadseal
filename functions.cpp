// Hue Hetherington / Sad Seal / functions.cpp : all functions of the project. prototypes in header.h

#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "header.h"

//*********** FUNCTIONS ******************************

// Loads user's statistics from the savefile userStat.txt to stats
int loadStats(UserStatistics &stats) {
    FILE *fptr;
    fptr = fopen("userStat.txt", "r");
    if (fptr == NULL) {
        error("Could not open userStat.txt to populate user statistics.");
        return -1; // Error opening file
    }
    fscanf(fptr, "Happiness: %d\nSealsCured: %d", &stats.happiness, &stats.sealsCured);
    snprintf(userStats.sealsCuredSTRING, sizeof(userStats.sealsCuredSTRING), "%d", stats.sealsCured);
    fclose(fptr);
    return 0;
}

// Save user's statistics from stats to the savefile userStat.txt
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

//Initializes a scene based on calledScene. initScene sets up the sprites as "active" based on what scene it is. For playable scenes, it is standardized. For non-playables, specialSceneSetup() is called.
void initScene(Scene scenes[], int index, Sprite sprites[], TextQueue textQ[],int &activeScene) {
    //clear();
    undrawGlobals(sprites, textQ); // undraws all global sprites. (sets them as not active)
    switch (scenes[index].type) {
        case 0: // playable scene

            sprites[8].active = true;
            sprites[8].frame[0] = index;
            
            initGlobalMenu(sprites, textQ, false);
            drawSeals(scenes, sprites, index);

            break;
        case 1:
            specialSceneSetup(scenes, index, sprites, textQ);
            break;
        default:
            error("Unknown scene type.");
            break;
    }
    activeScene = index;
    al_flip_display(); 
}

// Sets up activity of different sprites for custom scenes (like main menu, map, etc)
void specialSceneSetup(Scene scenes[], int index, Sprite sprites[], TextQueue textQ[]) {
    switch (index) {
        case 0:
            sprites[8].active = true;
            sprites[8].frame[0] = index;
            sprites[2].active = true;
            sprites[1].active = true;
            sprites[0].active = true;
            sprites[18].active = true;
            sprites[14].active = true;
            textQ[0].active = true;
            break;
        case 1:
            // setup the map
            sprites[8].active = true;
            sprites[8].frame[0] = index;
            sprites[0].active = true;
            sprites[10].active = true;
            sprites[15].active = true;
            sprites[16].active = true;
            sprites[17].active = true;
            //sprite[spritesformap].active = true;
            break;
        case 3:
            sprites[8].active = true;
            sprites[8].frame[0] = index;
            sprites[9].active = true;
            break;
        case 6: sprites[10].active = true;
                sprites[8].active = true;
                sprites[8].frame[0] = index;
                break;
        case 7: sprites[10].active = true;
                sprites[8].active = true;
                sprites[8].frame[0] = index;
                break;
        default:
            error("Unknown special scene index.");
            break;
    }
}

//sets the global menu (a certain group of globals for the regular tool buttons, etc) as active or not active (depends on "reverse")
void initGlobalMenu(Sprite sprites[], TextQueue textQ[], bool reverse) {
    bool activity = !reverse;
    sprites[5].active = activity;
    sprites[6].active = activity;
    sprites[10].active = activity;
    sprites[12].active = activity;
    sprites[14].active = activity;
    textQ[0].active = activity;
}

//creates NEW seals for a scene if none already exist. this populates the seals[] array of the specific scene with newly created seal info.
void newSeals(/*char* sealNames[], */Scene scenes[], int sceneIndex) {
    //checking if there are already seals in the scene
    if (scenes[sceneIndex].seals[0].name[0] == '\0') {
        for (int i = 0; i < scenes[sceneIndex].numSeals; i++) {
            scenes[sceneIndex].seals[i].happiness = 0;
            strcpy(scenes[sceneIndex].seals[i].name, sealNames[rando(2)]);
        }
    } else {
        error("Scene already has seals assigned.");
    }
}

//sets up seals for a scene, such as how many there are, their positions, costumes, etc. Also calls on "newSeals" if there are no seals for the scene.
void drawSeals(Scene scenes[], Sprite sprites[], int sceneIndex) {
    if (scenes[sceneIndex].seals[0].name[0] == '\0') {
        newSeals(scenes, sceneIndex);
    }
    sprites[4].active = true;
    sprites[13].active = true;
    sprites[4].numInstances = scenes[sceneIndex].numSeals;
    sprites[13].numInstances = scenes[sceneIndex].numSeals;
    for (int i = 0; i < scenes[sceneIndex].numSeals; i++) {
        //setup seal sprites
        sprites[4].pos[i] = scenes[sceneIndex].sealPositions[i];
        sprites[13].pos[i].x = scenes[sceneIndex].sealPositions[i].x + ((sprites[4].wh[0].width - sprites[13].wh[0].width) / 2);
        sprites[13].pos[i].y = scenes[sceneIndex].sealPositions[i].y - 60;
        sprites[4].wh[i] = sprites[4].wh[0]; //duplicating reg. size
        sprites[13].wh[i] = sprites[13].wh[0]; //duplicating reg. size
        sprites[4].frame[i] = 0; //default costume
        sprites[13].frame[i] = 0; //default costume
        // ADD MORE LOGIC ------------------------------------------------
        //al_draw_scaled_bitmap(sprites[4].skin[0], 0, 0, sprites[4].wh[0].width, sprites[4].wh[0].height, s(scenes[sceneIndex].sealPositions[i].x), s(scenes[sceneIndex].sealPositions[i].y), s(sprites[4].wh[0].width), s(sprites[4].wh[0].height), 0);
    }
}

//makes a sprite (spriteIndex) visually react, or stop visually reacting based on "reverse". called upon hovering. so far, only buttons visually react (turn darker colour)
void visReact(Sprite sprites[], int spriteIndex, int spriteInst, bool reverse) {
    if (!reverse) {
        switch (sprites[spriteIndex].type) {
            //button
            case 1: sprites[spriteIndex].frame[spriteInst] = (spriteInst * (sprites[spriteIndex].numCostumes / sprites[spriteIndex].numInstances)) + 1;
                                break;
            default: //must not have a reaction
                    break;
        }
    } else {
        switch (sprites[spriteIndex].type) {
            case 1: sprites[spriteIndex].frame[spriteInst] = (spriteInst * (sprites[spriteIndex].numCostumes / sprites[spriteIndex].numInstances));
                    break;
            default: //must not have a reaction
                    break;
        }
    }
}

//makes a sprite (spriteIndex) complete its relevant function upon being clicked. also allows for different instance reaction.
void spriteReact(Sprite sprites[], Scene scenes[], int spriteIndex, int spriteInstance) {
    switch (spriteIndex) {
        case 0: //exit
                gameActive = false;
                break;
        case 1: //info
                calledScene = 6;
                break;
        case 2: //map
                calledScene = 1;
                break;
        case 4: if (tool != -1 && scenes[activeScene].seals[spriteInstance].happiness < 100) {
                    scenes[activeScene].seals[spriteInstance].happiness += toolEffect[tool];
                    if (scenes[activeScene].seals[spriteInstance].happiness >= 100) {
                        userStats.sealsCured++;
                        saveStats(userStats);
                    }
                }
                break;
        case 5: for (int i = 0; i < scenes[activeScene].numSeals; i++) {
                    scenes[activeScene].seals[i].happiness -= 40;
                }
                break;
        case 6: if (sprites[11].active) {
                    sprites[11].active = false;
                } else {
                    sprites[11].active = true;
                }
                break;
        case 9: if (spriteInstance == 0){
                    calledScene = 0;
                } else {
                    for (int i = 0; i < 1; i++) {
                        printf("wow! you clicked me! this is a completely useless sprite!\n");
                    }
                }
                break;
        case 10: if (scenes[activeScene].type == 0) {
                calledScene = 1;
                } else {
                    calledScene = 0;
                }
                break;
        case 11: tool = spriteInstance;
                if (spriteInstance == 3) {
                    tool = -1;
                    sprites[11].active = false;
                }
                break;
        case 15: calledScene = 2;
                break;
        case 16: calledScene = 4;
                break;
        case 17: calledScene = 5;
                break;
        case 18: calledScene = 7;
                break;
        default: error("Unknown sprite index or no available reaction upon spriteReact.");
                break;
    }
}

//sets all global sprites and text pieces marked as active to inactive. 
void undrawGlobals(Sprite sprites[], TextQueue textQ[]) {
    //initGlobalMenu(sprites, textQ, true);
    for (int i = 0; i < MAXSPRITES; i++) {
        if (sprites[i].global) {
            sprites[i].active = false;
        }
    }
    for (int i = 0; i < MAXSPRITES; i++) {
        if (textQ[i].global) {
            textQ[i].active = false;
        }
    }
    sprites[4].active = false;
}

// sorts all active global sprites by their hierarchy into an array (sortedGlobals) filled of their reference IDs. lowest hierarchy level to highest.
void sortGlobalsByHierarchy(Sprite sprites[], int sortedGlobals[], int &numGlobals) {
    int tempGlobals[MAXSPRITES];
    numGlobals = 0;
    
    //finds all unsorted active globals
    for (int i = 0; i < MAXSPRITES; i++) {
        if (sprites[i].global && sprites[i].active) {
            tempGlobals[numGlobals] = i;
            numGlobals++;
        }
    }
    
    // Sort by hierarchy level
    for (int i = 0; i < numGlobals - 1; i++) {
        for (int j = 0; j < numGlobals - i - 1; j++) {
            if (sprites[tempGlobals[j]].heirarchy > sprites[tempGlobals[j + 1]].heirarchy) {
                // Swap
                int temp = tempGlobals[j];
                tempGlobals[j] = tempGlobals[j + 1];
                tempGlobals[j + 1] = temp;
            }
        }
    }
    
    // Copy sorted results to sortedGlobals array
    for (int i = 0; i < numGlobals; i++) {
        sortedGlobals[i] = tempGlobals[i];
    }
}

//returns a random number in between 0 and the specified index.
int rando(int index) {
    return rand() % index;
}

//prints a static (one written string) error message (msg[]) into the terminal
void error(const char msg[]) {
    printf("ERROR: %s\n", msg);
}

//returns the passed number (x) multiplied by SCREENSIZEMODIFIER. used to scaled coordinates and sizes for an adjusted window size.
float s(int x) {
    return x * SCREENSIZEMODIFIER;
}