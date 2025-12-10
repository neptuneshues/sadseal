    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
    #include <allegro5/allegro.h>
    #include <allegro5/allegro_image.h>
    #include <allegro5/allegro_font.h>
    #include <allegro5/allegro_ttf.h>   
    #include "header.h"
    
    //declarations
    int activeScene = 0;
    UserStatistics userStats = {100, 0};

    /*
    Scene scenes[20] = {    
    {"Main", 1, 0, {}, {{1, 2}, {9, 12}, {19, 220}}, 0, al_load_bitmap("assets/bg/sc0.png"), "The main menu of the game. First to start."},
    {"Map", 1, 0, {}, {}, 0, al_load_bitmap("assets/bg/sc1.png"), "The map of the campus that shows all playable scenes"},
    {"Busstop", 0, 2, {}, {}, 0, al_load_bitmap("assets/bg/sc2.png"), "A TransLink busstop. 2 seals"},

    // Add more scenes as needed
    };
    */ // CANNOT LOAD BITMAPS AT GLOBAL SCALE

    //seal names
    char sealNames[60][50] = {
        "Sammy",
        "Sally"
    };

    //game information
    char gameTitle[50] = "Sad Seal";
    char bio[200] = "A simulation of very sad seals in a very wintery season.";
    char author[50] = "Hue Hetherington";
    char copyright[50] = "© 2025 Hue Hetherington";
    float gameVersion = 0.2;
    float subGameVersion = 2;
    char gameVersionName[20] = "0 Sandpaper";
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
