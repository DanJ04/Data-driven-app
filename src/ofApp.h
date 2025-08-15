#pragma once

#include "ofMain.h"
#include "ofxJSON.h"
using namespace std;

class ofApp : public ofBaseApp {

public:
	//public funtion definitions
	void setup();
	void draw();
	void keyPressed(int key);
	void mousePressed(int x, int y, int button);
	void hpColour(int hp1, int hp2);
	void GeneratePokemon1();
	void GeneratePokemon2();
	void ResetGame();


	//enum class to handle the states of my app
	enum class States{MENU, BATTLE, GAMEOVER};
	States state;
	//background images
	ofImage menuBackgroundImage;
	ofImage battleBackgroundImage;
	//imported font
	ofTrueTypeFont PokeFont;

	
	//buttons
	ofImage PokeBallBtn;
	ofImage BattleBtn;

	//pokemon information
	string PokeName1;
	string PokeName2;
	ofImage PokeImg1;
	ofImage PokeImg2;
    string PokeHP1;
	string PokeHP2;

	string MoveNames[4];
	string MoveUrl[4];
	string MoveNum[4];

	string MoveNames2[4];
	string MoveUrl2[4];
	string MoveNum2[4];


	string MoveUsed;
	string MoveUsed2;

	int MoveCounter = 0;

	int BattleNum[4];
	int BattleNum2[4];

	int hp1;
	int hp2;

	//used in hpColor function 
	int initialHp1;
	int initialHp2;

	ofColor c1;
	ofColor c2;
	//starts at true as the player always makes the first move
	bool playerMove = true;
	//used to end the game and switch states
	bool GameOver = false;
	//used to determine who won
	bool Winner = false;


	// used to retrieve data in pokemon url
	ofxJSONElement json;
	//used to retrieve information regarding moves
	ofxJSONElement MovePower;


};
