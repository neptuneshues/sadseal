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

//width and height for use in other structs
struct WidthHeight {
    int width;
    int height;
};

//scene struct; contains all information about a scene, and the array of seals that populates it (if applicable)
struct Scene {
    char name[50]; // name of scene
    int type; //"type" refers to if its a playable scene, a cutscene, or a menu. 0 = playable, 1 = menu
    int numSeals; //number of seals the scene harbors
    Seal seals[20]; //the data for present seals in the scene. these are populated upon initialization. includes names, happiness
    Position sealPositions[20]; // positions of the seals in the scene. these values get applied to clones of the seal sprite.
    //background is referenced as a sprite. its costume is set to the scene id.x
    int spriteRefs[50]; // what sprites it references. its order determines heirarchy.
    int numSprites; // number of sprites referenced.
    char sceneBio[200]; // biography of the scene (for browsers of the backend only)
};

//sprite struct; contains all information about a sprite, including its various instances (clones) and costumes
struct Sprite {
    //an index for all sprites with coordination to a certain scene
    char nickname[50];
    int type; // 1 = button, 2 = animal, 3 = other, serves for more convenient actions upon click
    bool global; // if global, it is not associated with a specific scene
    int heirarchy; // for use of globals only: their heirarchy between eachother. (non-globals use their order in scene data) if non-global, 0
    bool seal; // only one sprite is a seal
    int sceneIndex; //what scene is it tied to? 0 if global/multiple
    int numInstances; // number of clones. either finite or, in case of seals, decided by initScene.
    int numCostumes; // how many skins does it have? (next value)
    ALLEGRO_BITMAP *skin[20]; // array to allow for multiple costumes (ie sad vs happy seal, or animated sprite)
    Position pos[20]; // array of positions, different positions for different instances (clones)
    WidthHeight wh[20]; // array for differently sized costumes. rarely different.
    bool animated; // do costumes switch regularly for animation?
    bool active; // is it active ? active sprites are printed (unless they are not referenced in scene data and are not global sprites)
    int frame[20]; // which costume is currently in use
    bool invisible; //if true, the clicking functions ignore this sprite's presence (ie, mouse cursor sprites, bg, static elements)
    bool timed; // if it dissapears after a certain amount of time
    int timer; // how many frames its lifespan is. value decreases as it counts down.
};

//user statistics struct; used to contain all information about the user's progress in the game.
struct UserStatistics {
    int happiness;
    int sealsCured;
    char sealsCuredSTRING[10]; //for rendering the number as text
};

//rgb for use in other structs where colour is needed.
struct Rgb {
    int r;
    int g;
    int b;
};

//text queue struct; contains all information about a text element that is rendered.
struct TextQueue {
    bool global;
    int sceneIndex;
    bool active;
    int numInstances;
    int font; // 0 = podkova, 1 = inter
    int fontSize;
    Position pos[10];
    Rgb colour;
    char *output;
};

//************ GLOBALS ******************************
extern int activeScene;
extern int calledScene; //if this changes, stuff is done and activeScene ultimately gets changed to comply.
extern bool gameActive; //used to keep while() loop running. turns false to end game.
extern UserStatistics userStats;
extern Position ms;

//main arrays of scenes and sprites
extern Scene scenes[20];
extern Sprite sprites[100];
extern TextQueue textQ[100];

extern int globalsPresent[20];

//seal names
extern char sealNames[5][50];

//game functionality
extern int tool; //which tool the user is using on the seals, 0 = chocolate, 1 = pats, 2 = academic validation, 3 = none
extern int toolEffect[20]; // effects of each tool (- or + value on happiness)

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

//please change for smaller/larger screen sizes.
#define SCREENSIZEMODIFIER 0.5

//max amount of sprites. 
#define MAXSPRITES 100

//prototypes -- see functions.cpp for details on a function
void initScene(Scene scenes[], int index, Sprite sprites[], TextQueue textQ[], int &activeScene);
void specialSceneSetup(Scene scenes[], int index, Sprite sprites[], TextQueue textQ[]);
int loadStats(struct UserStatistics &stats);
int saveStats(struct UserStatistics &stats);
int rando(int index);
void error(const char msg[]);
void newSeals(/*char* sealNames[], */Scene scenes[], int sceneIndex);
float s(int x);
void initGlobalMenu(Sprite sprites[], TextQueue textQ[], bool reverse);
void drawSeals(Scene scenes[], Sprite sprites[], int sceneIndex);
void visReact(Sprite sprites[], int spriteIndex, int spriteInst,bool reverse);
void spriteReact(Sprite sprites[], Scene scenes[], int spriteIndex, int spriteInstance);
void undrawGlobals(Sprite sprites[], TextQueue textQ[]);
void sortGlobalsByHierarchy(Sprite sprites[], int sortedGlobals[], int &numGlobals);