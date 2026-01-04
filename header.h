#include <stdio.h>
#include <string.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>

//*********** STRUCTS ******************************

//the original seal struct, which contains all information about a seal. available via a scene
struct Seal {
    char name[50];
    int happiness;
};

//positioning for use in other structs
struct Position {
    float x;
    float y;
};

struct WidthHeight {
    int width;
    int height;
};

//scene struct; contains all information about a scene, and the array of seals that populates it (if applicable)
struct Scene {
    char name[50];
    int type;
    //"type" refers to if its a playable scene, a cutscene, or a menu. 0 = playable, 1 = menu, 2 = cutscene
    int numSeals;
    Seal seals[20];
    Position sealPositions[20]; // positions of the seals in the scene
    int rating;
    ALLEGRO_BITMAP *bg;
    int spriteRefs[50];
    int numSprites;
    char sceneBio[200];
    int width;
    int height;
};

struct Sprite {
    //an index for all sprites with coordination to a certain scene
    char nickname[50];
    int type; // 1 = button, 2 = animal, 3 = other, serves as sole heirarchal instructions for global sprites
    bool global; // if global, it is not associated with a specific scene
    bool seal; 
    int sceneIndex; //what scene is it tied to? 0 if global/multiple
    int numInstances; // how many appear on screen? used for seal clones - this gets populated by initScene, its data being unique to Scene struct
    int numCostumes;
    ALLEGRO_BITMAP *skin[20]; // array to allow for multiple costumes (ie sad vs happy seal, or animated sprite)
    Position pos[20]; // array, populated by initScene (different positions for instances)
    WidthHeight wh[20]; // array for differently sized costumes
    bool animated; // do costumes switch regularly for animation? (mostly redundant)
    bool active; // is it active ? if it is, its sceneIndex is equal to activeScene, and it is referenced in its corresponding Scene array row, then it will be printed
    int frame[20]; // which costume is currently being used
    bool invisible; //if true, the clicking function ignores this sprites presence (ie, mouse cursor sprite, bg, static elements)
    bool timed;
    int timer;

};

struct UserStatistics {
    int happiness;
    int sealsCured;
};

//************ GLOBALS ******************************
extern int activeScene;
extern int calledScene; //if this changes, stuff is done and activeScene ultimately gets changed to comply.
extern bool gameActive;
extern UserStatistics userStats;
extern Position ms;

extern Scene scenes[20];
extern Sprite sprites[100];

//seal names
extern char sealNames[2][50];

//game functionality
extern int tool; //which tool the user is using on the seals, 0 = yell, 1 = um yeah
extern int toolEffect[20];

//game information
extern char gameTitle[50];
extern char bio[200];
extern char author[50];
extern char copyright[50];
extern float gameVersion;
extern float subGameVersion;
extern char gameVersionName[20];

#define DISPLAY_W 2500
#define DISPLAY_H 1500

#define SCREENSIZEMODIFIER 0.5

#define MAXSPRITES 100

//The user's stats
/*
//now declared in main.cpp for time being
Scene scenes[20] = {
    {"Main", 1, 0, {}, {{1, 2}, {9, 12}, {19, 220}}, 0, al_load_bitmap("assets/bg/sc0.png"), "The main menu of the game. First to start."},
    {"Map", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc1.png"), "The map of the campus that shows all playable scenes"},
    {"Busstop", 0, 2, {}, {}, 0, al_load_bitmap("assets/bg/sc2.png"), "A TransLink busstop. 2 seals"},

    // Add more scenes as needed
};
*/

//prototypes
void clear();
void initScene(Scene scenes[], int index, Sprite sprites[], int &activeScene);
void specialSceneSetup(Scene scenes[], int index, Sprite sprites[]);
int loadStats(struct UserStatistics &stats);
int saveStats(struct UserStatistics &stats);
int rando(int index);
void error(const char msg[]);
void newSeals(/*char* sealNames[], */Scene scenes[], int sceneIndex);
float s(int x);
void initGlobalMenu(Sprite sprites[], bool reverse);
void drawSeals(Scene scenes[], Sprite sprites[], int sceneIndex);
void debug(const char msg[]);
void visReact(Sprite sprites[], int spriteIndex, int spriteInst,bool reverse);
void spriteReact(Sprite sprites[], Scene scenes[], int spriteIndex, int spriteInstance);
void undrawGlobals(Sprite sprites[]);