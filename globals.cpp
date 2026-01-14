//Hue Hetherington / Sad Seal / globals.cpp : definitions of global variables. declarations in header.h
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>   
#include "header.h"

//scenes and sprites have been defined in MAIN.CPP 

//declarations of global variables (not definitions. those are in main.cpp)
int activeScene = 1000;
int calledScene = 0;
bool gameActive = false;
UserStatistics userStats = {100, 0};
Position ms = {0, 0};

int globalsPresent[20] = {0};

int tool = -1;
int toolEffect[20] = {20, 5, 10, 0};

//seal names
char sealNames[5][50] = {
    "Swimmy",
    "Snows",
    "Swift",
    "Shady",
    "Sparkle",
};


//game information
char gameTitle[50] = "Sad Seal";
char bio[200] = "A simulation of very sad seals in a very wintery season.";
char author[50] = "Hue Hetherington";
char copyright[50] = "© 2026 Hue Hetherington";
float gameVersion = 0.9;
float subGameVersion = 9;
char gameVersionName[20] = "Whistleblower";
