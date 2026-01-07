    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
    #include <allegro5/allegro.h>
    #include <allegro5/allegro_image.h>
    #include <allegro5/allegro_font.h>
    #include <allegro5/allegro_ttf.h>   
    #include "header.h"

    //"SCENES" have been defined in MAIN.CPP 

    //MAKE FUNCTION TO DECLARE SCENES IN HERE. CALL ON IN MAIN.CPP.
    
    //declarations
    int activeScene = 1000;
    int calledScene = 0;
    bool gameActive = false;
    UserStatistics userStats = {100, 0};
    Position ms = {0, 0};

    int globalsPresent[20] = {0};

    int tool = -1;
    int toolEffect[20] = {20, 5, 10, 0};

    //seal names
    char sealNames[2][50] = {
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
