#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>

//prototypes
void clear();
void initScene(struct Scene scenes[], int index);
void specialSceneSetup(int index);
int loadStats(struct UserStatistics &stats);
int saveStats(struct UserStatistics &stats);
void newSeals(struct Scene scenes[], int sceneIndex);
int rando(int index);
void error(char msg[]);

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

//scene struct; contains all information about a scene, and the array of seals that populates it (if applicable)
struct Scene {
    char name[50];
    int type;
    //"type" refers to if its a playable scene, a cutscene, or a menu. 0 = playable, 1 = menu, 2 = cutscene
    int numSeals;
    Seal seals[20];
    Position sealPositions[20]; // positions of the seals in the scene
    int rating;
    //char bgPath[100];
    ALLEGRO_BITMAP *bg;
    char sceneBio[200];
};

struct Sprite {
    //an index for all sprites with coordination to a certain scene
    int type; // or something
    bool global;
    int sceneIndex;
    ALLEGRO_BITMAP *skin;
    Position pos;
};

struct UserStatistics {
    int happiness;
    int sealsCured;
};

//*********** GLOBAL VARIABLES ******************************

int activeScene;
#define SIZE_W 2500
#define SIZE_H 1500

//The user's stats
UserStatistics userStats;

Scene scenes[20];

/*
//now declared in main.cpp for time being
Scene scenes[20] = {
    {"Main", 1, 0, {}, {{1, 2}, {9, 12}, {19, 220}}, 0, al_load_bitmap("assets/bg/sc0.png"), "The main menu of the game. First to start."},
    {"Map", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc1.png"), "The map of the campus that shows all playable scenes"},
    {"Busstop", 0, 2, {}, {}, 0, al_load_bitmap("assets/bg/sc2.png"), "A TransLink busstop. 2 seals"},

    // Add more scenes as needed
};
*/

//seal names
const char sealNames[60][50] = {
    "Sammy",
    "Sally",
    "Sid",
    "Sophie",
    "Steve",
    "Sunny",
    "Spike",
    "Sugar",
    "Smokey",
    "Shadow",
    "Snowball",
    "Squeaky",
    "Squirt",
    "Salty",
    "Sprinkles",
    "Snickers",
    "Scooter",
    "Sundae",
    "Swimmy",
    "Snappy",
    "Sailor",
    "Socks",
    "Sparky",
    "Sushi",
    "Snooze",
    "Sarge",
    "Smitty",   
    "Scrappy",
    "Snoopy",
    "Sable",
    "Sundance",
    "Sprocket",
    "Sultan",
    "Sage",
    "Sparrow",
    "Slick",
    "Smudge",
    "Karl Marx",
    "Snuggle",
    "Sprout",
    "Swifty",
    "Swoosh",
    "Sizzle",
    "Squall",
    "Scamp",
    "Snazzy",
    "Nelson Mandela",
    "Sprocket",
    "Swirl",
    "Sundae",
};

//game information
const char gameTitle[50] = "Sad Seal";
const char bio[200] = "A simulation of very sad seals in a very wintery season.";
const char author[50] = "Hue Hetherington";
const char copyright[50] = "© 2025 Hue Hetherington";
const float gameVersion = 0.0;
const char gameVersionName[20] = "0 Sandpaper";
/* name possibilites:
- courier
- whistleblower
- poly
- sandpaper
- velcro
- kiln
- brick
- concrete
- gravel
- flint
- pumice
- sandstone
- chalk
- talc
- soapstone
- slate
- marble
- granite
- basalt
*/
/*Game LOG
- 0.0, 1 Dec - present

*/