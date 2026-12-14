#include "ofApp.h"

// Set up the application
void ofApp::setup() {
	ofSetWindowShape(900, 650);
	ofSetBackgroundColor(240, 240, 240);

	// Read the TMDB API key from a private file
	apiKey = ofBufferFromFile("api_key.txt").getText();
	apiKey.erase(apiKey.find_last_not_of(" \n\r\t") + 1);

	ofRegisterURLNotification(this);
}

void ofApp::update() {
}

// Draw the basic Film Finder interface
void ofApp::draw() {
	ofSetColor(0);
	ofDrawBitmapString("FILM FINDER", 30, 40);
	ofDrawBitmapString("Search: " + searchText, 30, 90);

	// Search button
	ofSetColor(180, 200, 230);
	ofDrawRectangle(30, 110, 120, 35);

	ofSetColor(0);
	ofDrawBitmapString("SEARCH", 60, 132);
	ofDrawBitmapString(status, 30, 175);

	// Display film titles and release dates
	int y = 210;

	for (auto &film : films) {
		string title = film.value("title", string("Unknown"));
		string date = film.value("release_date", string("N/A"));

		ofDrawBitmapString(title + " (" + date + ")", 30, y);
		y += 25;

		if (y > 620) break;
	}
}

// Handle keyboard input
void ofApp::keyPressed(int key) {
	if (key == OF_KEY_RETURN) {
		searchFilms();
	}
	else if (key == OF_KEY_BACKSPACE) {
		if (!searchText.empty()) {
			searchText.pop_back();
		}
	}
	else if (key >= 32 && key <= 126) {
		searchText += (char)key;
	}
}

// Handle the search button
void ofApp::mousePressed(int x, int y, int button) {
	if (x >= 30 && x <= 150 && y >= 110 && y <= 145) {
		searchFilms();
	}
}

// Send a film search request to TMDB
void ofApp::searchFilms() {
	if (searchText.empty()) {
		status = "Please enter a film title";
		return;
	}

	if (apiKey.empty()) {
		status = "TMDB API key is missing";
		return;
	}

	string query = searchText;
	ofStringReplace(query, " ", "%20");

	string url =
		"https://api.themoviedb.org/3/search/movie?api_key="
		+ apiKey + "&query=" + query;

	status = "Searching...";
	films = ofJson::array();

	ofLoadURLAsync(url, "filmSearch");
}

// Process the API response
void ofApp::urlResponse(ofHttpResponse &response) {
	if (response.request.name != "filmSearch") return;

	if (response.status != 200) {
		status = "Search failed";
		return;
	}

	try {
		ofJson data = ofJson::parse(response.data.getText());
		films = data.value("results", ofJson::array());

		status = films.empty() ? "No films found" : "Results:";
	}
	catch (...) {
		status = "Error reading film data";
	}
}

