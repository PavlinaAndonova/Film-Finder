#pragma once

// Include the main openFrameworks library.
#include "ofMain.h"

// Define the Film Finder application class.
// It inherits functionality from the openFrameworks base class.
class ofApp : public ofBaseApp {
public:
	
	// Runs once when the application starts.
	void setup();
	
	// Runs repeatedly to update the application.
	void update();
	
	// Draws the interface, search results and film details.
	void draw();
	
	// Handles keyboard input, including typing and Enter.
	void keyPressed(int key);
	
	// Handles mouse clicks on buttons and film results.
	void mousePressed(int x, int y, int button);
	
	// Receives and processes responses from the TMDB API.
	void urlResponse(ofHttpResponse &response);

	// Validates user input and sends a film search request.
	void searchFilms();

	// Stores the TMDB API key used to access film data.
	   // Keep the actual key private and out of public GitHub.
	string apiKey = "";
	
	// Stores the film title entered by the user.
	string searchText = "";
	
	// Stores messages displayed to the user.
	// For example, search progress or error messages.
	string status = "Enter a film title to search.";

	// Stores the film results returned by the TMDB API.
	// Initially creates an empty JSON array.
	ofJson films = ofJson::array();
	
	// Stores the index of the selected film.
	// -1 means that no film is currently selected.
	int selectedFilm = -1;
	
	// Tracks whether an API search is currently running.
	// Prevents multiple simultaneous search requests.
	bool searching = false;
};





