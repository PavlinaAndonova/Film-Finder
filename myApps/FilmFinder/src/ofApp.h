#pragma once
#include "ofMain.h"

class ofApp : public ofBaseApp {
public:
	void setup();
	void update();
	void draw();
	void keyPressed(int key);
	void mousePressed(int x, int y, int button);
	void urlResponse(ofHttpResponse &response);

	void searchFilms();

	string apiKey = "da102738c0ab011a5d8ed6e5aa235bc6";
	string searchText = "";
	string status = "Enter a film title to search.";

	ofJson films = ofJson::array();
	int selectedFilm = -1;
	bool searching = false;
};





