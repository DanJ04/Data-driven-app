#include "ofApp.h"
#include <iostream>

//--------------------------------------------------------------
void ofApp::setup() {

    // API documentation can be found at: https://pokeapi.co/docs/v2
        //starts in menu state
    state = States::MENU;

    //load neccessary images into variables
    menuBackgroundImage.load("menuBackImg.jpg");
    battleBackgroundImage.load("backimg.png");
    PokeBallBtn.load("pokeball.png");
    BattleBtn.load("pokeball.png");

    //load font 
    PokeFont.load("Pokemon Classic.ttf", 25);

    GeneratePokemon1();
    GeneratePokemon2();

}

//use a function to generate each pokemon allowing me to restart the game
void ofApp::GeneratePokemon1() {
    //generate random pokemon and add it's number to the url
    string p1 = std::to_string((int)ofRandom(0, 1025));
    cout << p1 << ", ";
    string startUrl = "https://pokeapi.co/api/v2/pokemon/";
    startUrl.append(p1);


    //gets user pokemon name and image using generated URL
    json.open(startUrl);
    string name = json["name"].asString();
    cout << "NAME:" << name << endl;
    PokeName1.assign(name);
    string sprite = json["sprites"]["front_default"].asString();
    cout << "Sprite URL:" << sprite << endl;
    PokeImg1.load(sprite);




    //gets users pokemon hp stat
    if (json["stats"].isArray()) {
        //accesses "stats"
        const auto& statsArray = json["stats"];

        //loops until it finds base stat(which is the hp I'm looking for)
        for (const auto& stat : statsArray) {
            if (stat["stat"]["name"] == "hp" && stat["base_stat"].isInt()) {
                //retrieves the stat and stores it in a variable
                hp1 = stat["base_stat"].asInt();
                break;
            }
        }
    }
    cout << "HP: " << hp1 << endl;
    //assigns it to a string to be able to print it and keep it as an integer for later calculations
    PokeHP1.assign(ofToString(hp1));

    //gathers Pokemons starting hp to be used in the hpColor function
    initialHp1 = hp1;



    //code to store 4 of the pokemons moves and new json for power score retrieval 
    if (json["moves"].isArray()) {
        const auto& movesArray = json["moves"];

        cout << "Moves:" << endl;
        //loops 4 times to get 4 moves and stores each in an array
        for (int i = 0; i < 4 && i < movesArray.size(); ++i) {
            const auto& moveData = movesArray[i]["move"];
            MoveNames[i] = moveData["name"].asString();
            MoveUrl[i] = moveData["url"].asString();

            cout << "Move Name: " << MoveNames[i] << endl;
            //opens the move url and gets the power value of that move in an array
            MovePower.open(MoveUrl[i]);
            int power = MovePower["power"].asInt();
            //power is divided by 4 to lengthen gameplay
            cout << "Power:" << power / 4 << endl;
            BattleNum[i] = power / 4;
            MoveNum[i].assign(ofToString(power / 4));

        }
    }
    else {
        cout << "No moves found for this Pokémon." << endl;
    }

}
void ofApp::GeneratePokemon2(){
        //-----------------------------POKEMON 2-----------------------------------------------------*
        
        //used the same process to retrieve data as the first pokemon

        string p2 = std::to_string((int)ofRandom(0, 1025));
        cout << p2 << ", ";
        string startUrl2 = "https://pokeapi.co/api/v2/pokemon/";
        startUrl2.append(p2);

        
        json.open(startUrl2);
        string name2 = json["name"].asString();
        cout << "NAME:" << name2 << endl;
        PokeName2.assign(name2);

        string sprite2 = json["sprites"]["front_default"].asString();
        cout << "Sprite URL:" << sprite2 << endl;
        PokeImg2.load(sprite2);

        /* hp stat*/
        if (json["stats"].isArray()) {
            const auto& statsArray = json["stats"];

            for (const auto& stat : statsArray) {
                if (stat["stat"]["name"] == "hp" && stat["base_stat"].isInt()) {
                    hp2 = stat["base_stat"].asInt();
                    break;
                }
            }
        }
        cout << "HP: " << hp2 << endl;
        PokeHP2.assign(ofToString(hp2));
        initialHp2 = hp2;



        /*code to get 4 of the OPPONENT pokemons moves and new json for power score retrieval*/
        if (json["moves"].isArray()) {
            const auto& movesArray2 = json["moves"];

            cout << "Moves:" << endl;
            for (int i = 0; i < 4 && i < movesArray2.size(); ++i) {
                const auto& moveData2 = movesArray2[i]["move"];
                MoveNames2[i] = moveData2["name"].asString();
                MoveUrl2[i] = moveData2["url"].asString();

                cout << "Move Name: " << MoveNames2[i] << endl;

                MovePower.open(MoveUrl2[i]);
                int power2 = MovePower["power"].asInt();
                cout << "Power:" << power2 / 4 << endl;
                BattleNum2[i] = power2 / 4;
                MoveNum2[i].assign(ofToString(power2 / 4));

            }
        }
        else {
            cout << "No moves found for this Pokémon." << endl;
        }



    }


//--------------------------------------------------------------
void ofApp::draw() {
    //draws MENU screen

    if (state == States::MENU) {
         menuBackgroundImage.draw(0, 0, ofGetWidth(), ofGetHeight());   
        PokeFont.drawString("1v1 Battle Game", 790, 625);
        PokeBallBtn.draw(875, 650, 216, 217);
        PokeFont.drawString("Press to play", 810, 900);
    }

    //draws BATTLE screen
    else if (state == States::BATTLE) {
        
        battleBackgroundImage.draw(0, 0, ofGetWidth(), ofGetHeight());

        PokeFont.drawString("Click the Pokeball to make", 1200, 150);
        PokeFont.drawString(PokeName2 + "'s move",1200,200 );
        BattleBtn.draw(1350, 250, 160, 160);
        

        PokeImg1.draw(10, 800, 200, 200);

        ofSetColor(0);
        PokeFont.drawString(PokeName1, 50, 650);
       
        ofSetColor(255);
        PokeImg2.draw(1300, 800, 200, 200);

       
        PokeFont.drawString(PokeName2, 1340, 650);
        ofSetColor(255);
        
       


        PokeFont.drawString("Use keys 1-4 to make your move:", 10, 200);

        PokeFont.drawString("4." + MoveNames[0], 10, 340);
        PokeFont.drawString("3." + MoveNames[1], 10, 310);
        PokeFont.drawString("2." + MoveNames[2], 10, 280);
        PokeFont.drawString("1." + MoveNames[3], 10, 250);

        PokeFont.drawString(MoveNum[0], 500, 340);
        PokeFont.drawString(MoveNum[1], 500, 310);
        PokeFont.drawString(MoveNum[2], 500, 280);
        PokeFont.drawString(MoveNum[3], 500, 250);


        //calls the hpColor function before HP is drawn
        hpColour(hp1, hp2);

        ofSetColor(0);
        ofDrawRectangle(40, 655, 200, 40);

        ofSetColor(c1);
        PokeFont.drawString("HP:" + PokeHP1, 40, 685);
        ofSetColor(255);
        ofSetColor(0);
        ofDrawRectangle(1330, 655, 200, 40);

        ofSetColor(c2);
        PokeFont.drawString("HP:" + PokeHP2, 1330, 685);
        ofSetColor(255);

        //if it is the players move display what move they make
        if (playerMove) {
            if (hp1 > 0) {
                ofSetColor(0);
                PokeFont.drawString(PokeName1 + " used " + MoveUsed, 40, 1000);
                ofSetColor(255);
            }
           
        }

        
        //if it is the opponents move display their move
        if (!playerMove) {

            if (hp2 > 0) {
                ofSetColor(255);
                PokeFont.drawString(PokeName2 + " used " + MoveUsed2, 1100, 1000);
            }
            
        }

        //if either player is defeated switch states to GAMEOVER 
        if (GameOver) {
            state = States::GAMEOVER;
        }

    }
        //draws GAMEOVER screen
        else if (state == States::GAMEOVER) {
        ofSetColor(255);
            PokeFont.drawString("Game Over", 500, 300);
           
            if (Winner) {
                ofBackground(83, 193, 148);
                ofSetColor(255);
                
                PokeFont.drawString(PokeName1 + " WINS!", 700, 400);
                PokeImg1.draw(700, 500, 500, 500);
                ofSetColor(255);
            }
            else {
                ofBackground(200, 76, 76);
                ofSetColor(255);
                PokeFont.drawString(PokeName2 + " WINS!", 700, 400);
                PokeImg2.draw(700, 500, 500, 500);
                ofSetColor(255);
            }
             PokeFont.drawString("Press 'R' to play again", 1300, 1000);
        }

}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {

    //if it is now the players move make a move depending on which they choose
    if (MoveCounter == 0) {

        playerMove = true;

        switch (key) {
        case '1':
            //updated hp is equal to the hp value minus the power of move 1
            hp2 = hp2 - BattleNum[3];
            //if opponent is not defeated update their hp score
            if (hp2 > 0) {
                cout << "New HP score:" << hp2 << endl;
                PokeHP2.assign(ofToString(hp2));
            }
            //if opponent is defeated by that move then hp = 0, switch states and register the player as the winner
            else {
                hp2 = 0;
                PokeHP2.assign(ofToString(hp2));
                GameOver = true;
                Winner = true;
              
            }
            //defines what move was made
            MoveUsed = MoveNames[3];
            //adds to move counter
            MoveCounter = MoveCounter + 1;

            break;

        case '2':
            hp2 = hp2 - BattleNum[2];
            if (hp2 > 0) {
                cout << "New HP score:" << hp2 << endl;
                PokeHP2.assign(ofToString(hp2));
            }
            else {
                hp2 = 0;
                PokeHP2.assign(ofToString(hp2));
                GameOver = true;
                Winner = true;

            }
            MoveUsed = MoveNames[2];
            MoveCounter = MoveCounter + 1;

            break;

        case '3':
            hp2 = hp2 - BattleNum[1];
            if (hp2 > 0) {
                cout << "New HP score:" << hp2 << endl;
                PokeHP2.assign(ofToString(hp2));
            }
            else {
                hp2 = 0;
                PokeHP2.assign(ofToString(hp2));
                GameOver = true;
                Winner = true;
            }
            MoveUsed = MoveNames[1];
            MoveCounter = MoveCounter + 1;

            break;
        case '4':
            hp2 = hp2 - BattleNum[0];
            if (hp2 > 0) {
                cout << "New HP score:" << hp2 << endl;
                PokeHP2.assign(ofToString(hp2));
            }
            else {
                hp2 = 0;
                PokeHP2.assign(ofToString(hp2));
                GameOver = true;
                Winner = true;
            }
            MoveUsed = MoveNames[0];
            MoveCounter = MoveCounter + 1;

            break;
        }
    }

    //benificial for testing purposes
    cout << "Move count:" << MoveCounter << endl;


    //ensures hp doesnt go lower than zero
    if (hp1 <= 0) {
        hp1 = 0;
    }
    if (hp2 <= 0) {
        hp2 = 0;
    }

    //restart functionality
    if (state == States::GAMEOVER) {
        if (key == 'r' || key == 'R') {
            ResetGame();
        }
    }


}
//--------------------------------------------------------------

void ofApp::mousePressed(int x, int y, int button) {
    //if the play button is clicked, go to BATTLE state
    if (state == States::MENU) {
        if (x >= 875 && x <= 875 + 216 && y >= 650 && y <= 650 + 217) {

            state = States::BATTLE;
        }
    }
    //if the opponents move button is clicked
    if (x >= 1350 && x <= 1350 + 160 && y >= 250 && y <= 250 + 160) {

        //player move is now false is it is not their turn
        playerMove = false;

        switch (MoveCounter) {
        case 1:
            //generates a random move 1-4
            int RandomMove = ofRandom(0, 4);
            hp1 = hp1 - BattleNum2[RandomMove];

            if (hp1 > 0) {
                cout << "New HP for your pokemon:" << hp1 << endl;
                PokeHP1.assign(ofToString(hp1));
            }
            else {
                hp1 = 0;
                PokeHP1.assign(ofToString(hp1));
                GameOver = true;
            }

            MoveUsed2 = MoveNames2[RandomMove];
            MoveCounter = 0;
            break;
        }

    }


}
//--------------------------------------------------------------
void ofApp::hpColour(int hp1, int hp2) {
    //stores percentage thresholds for each colour(easy to alter this way)

    float thresholdRed = 0.2;    // 20% of initial HP
    float thresholdOrange = 0.4; // 40% of initial HP
    float thresholdGreen = 0.8;  // 80% of initial HP

    // Color for hp1
    if (hp1 < thresholdRed * initialHp1) {
        c1.set(241, 46, 40); // Red
    }
    else if (hp1 < thresholdOrange * initialHp1) {
        c1.set(243, 134, 48); // Amber
    }
    else if (hp1 > thresholdGreen * initialHp1) {
        c1.set(146, 204, 177); // Green
    }

    // Color for hp2
    if (hp2 < thresholdRed * initialHp2) {
        c2.set(241, 46, 40); // Red
    }
    else if (hp2 < thresholdOrange * initialHp2) {
        c2.set(243, 134, 48); // Amber
    }
    else if (hp2 > thresholdGreen * initialHp2) {
        c2.set(146, 204, 177); // Green
    }
}
void ofApp::ResetGame() {
    // Reset all variables to their initial state
    MoveCounter = 0;
    GameOver = false;
    Winner = false;

    // Reset Pokémon variables and generate new Pokémon
    GeneratePokemon1();
    GeneratePokemon2();

    // Sets the game state back to MENU
    state = States::MENU;
}

