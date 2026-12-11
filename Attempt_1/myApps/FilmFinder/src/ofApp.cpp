#include "ofApp.h"

void ofApp::setup() {
	ofSetWindowTitle("Film Finder");
	ofSetWindowShape(1000, 700);
	ofRegisterURLNotification(this);
}

void ofApp::update() {
}

void ofApp::draw() {
	ofBackground(15, 24, 39);

	// Header
	ofSetColor(30, 45, 65);
	ofDrawRectangle(0, 0, 1000, 100);

	ofSetColor(255);
	ofDrawBitmapString("FILM FINDER", 50, 45);
	ofDrawBitmapString("Search films using TMDB", 50, 70);

	// Search box
	ofSetColor(30, 45, 65);
	ofDrawRectRounded(50, 130, 900, 100, 10);

	ofSetColor(255);
	ofDrawBitmapString("FILM TITLE", 70, 160);

	ofSetColor(15, 24, 39);
	ofDrawRectRounded(180, 140, 550, 45, 6);

	ofSetColor(255);
	ofDrawBitmapString(searchText, 195, 168);

	// Search button
	ofSetColor(30, 150, 190);
	ofDrawRectRounded(760, 140, 160, 45, 8);

	ofSetColor(255);
	ofDrawBitmapString("SEARCH", 805, 168);

	// Status
	ofSetColor(170, 200, 220);
	ofDrawBitmapString(status, 70, 210);

	// Results list
	ofSetColor(30, 45, 65);
	ofDrawRectRounded(50, 260, 400, 390, 10);

	ofSetColor(255);
	ofDrawBitmapString("SEARCH RESULTS", 70, 290);

	int limit = std::min((int)films.size(), 10);

	for (int i = 0; i < limit; i++) {
		string title = films[i].value("title", "Unknown");
		int y = 325 + i * 30;

		if (selectedFilm == i) {
			ofSetColor(30, 150, 190);
		} else {
			ofSetColor(200, 215, 230);
		}

		if (title.size() > 38) {
			title = title.substr(0, 35) + "...";
		}

		ofDrawBitmapString(title, 70, y);
	}

	// Film details
	ofSetColor(30, 45, 65);
	ofDrawRectRounded(475, 260, 475, 390, 10);

	ofSetColor(255);
	ofDrawBitmapString("FILM DETAILS", 495, 290);

	if (selectedFilm >= 0 && selectedFilm < films.size()) {
		ofJson film = films[selectedFilm];

		string title = film.value("title", "Unknown");
		string date = film.value("release_date", "Unknown");
		string overview = film.value("overview", "No summary available.");

		ofSetColor(200, 215, 230);
		ofDrawBitmapString("Title: " + title, 495, 330);
		ofDrawBitmapString("Release date: " + date, 495, 365);

		// Wrap the plot summary onto multiple lines.
		string wrapped = "";
		int lineLength = 0;

		for (char c : overview) {
			wrapped += c;
			lineLength++;

			if (lineLength >= 48 && c == ' ') {
				wrapped += "\n";
				lineLength = 0;
			}
		}

		ofDrawBitmapString("Plot summary:", 495, 410);
		ofDrawBitmapString(wrapped, 495, 440);
	}
}

void ofApp::keyPressed(int key) {
	if (key == OF_KEY_BACKSPACE) {
		if (!searchText.empty()) {
			searchText.pop_back();
		}
	}
	else if (key == OF_KEY_RETURN) {
		searchFilms();
	}
	else if (key >= 32 && key <= 126) {
		if (searchText.size() < 50) {
			searchText += (char)key;
		}
	}
}

void ofApp::mousePressed(int x, int y, int button) {
	// Search button
	if (x >= 760 && x <= 920 &&
		y >= 140 && y <= 185) {
		searchFilms();
	}

	// Select a film from the results list.
	if (x >= 70 && x <= 430 &&
		y >= 305 && y <= 605) {

		int index = (y - 310) / 30;

		if (index >= 0 && index < films.size() &&
			index < 10) {
			selectedFilm = index;
		}
	}
}

void ofApp::searchFilms() {
	if (searching) return;

	if (searchText.empty()) {
		status = "Please enter a film title.";
		return;
	}

	if (apiKey.empty()) {
		status = "Please configure your TMDB API key.";
		return;
	}

	searching = true;
	status = "Searching...";
	films = ofJson::array();
	selectedFilm = -1;

	string query = "";

	for (char c : searchText) {
		if (c == ' ') {
			query += "%20";
		} else {
			query += c;
		}
	}

	string url =
		"https://api.themoviedb.org/3/search/movie?api_key=" +
		apiKey + "&query=" + query;

	ofLoadURLAsync(url, "filmSearch");
}

void ofApp::urlResponse(ofHttpResponse &response) {
	if (response.request.name != "filmSearch") return;

	searching = false;

	if (response.status != 200) {
		status = "API error: " + ofToString(response.status);
		return;
	}

	try {
		ofJson data = ofJson::parse(response.data.getText());

		if (data.contains("results") &&
			data["results"].is_array()) {

			films = data["results"];

			if (films.empty()) {
				status = "No films found.";
			} else {
				status = ofToString(films.size()) +
						 " results found. Select a film.";
			}
		}
	}
	catch (...) {
		status = "Error reading film information.";
	}
}







