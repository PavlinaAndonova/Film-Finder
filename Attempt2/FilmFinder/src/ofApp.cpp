#include "ofApp.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

// Film Finder - Purple Cinema Theme

namespace {
	const ofColor background(17, 16, 30);
	const ofColor header(26, 21, 43);
	const ofColor panel(34, 27, 53);
	const ofColor inputBackground(19, 16, 33);
	const ofColor purple(124, 58, 237);
	const ofColor purpleHover(145, 83, 250);
	const ofColor selectedPurple(109, 40, 217);
	const ofColor white(250, 248, 255);
	const ofColor muted(190, 180, 213);
	const ofColor accent(196, 165, 255);

	// Shorten long film titles
	string shortenText(const string& text, int maxLength) {
		if ((int)text.size() <= maxLength) {
			return text;
		}

		return text.substr(0, maxLength - 3) + "...";
	}

	// Wrap plot summaries inside the details panel
	string wrapText(const string& text, int maxLength,
					int maxLines) {
		std::istringstream words(text);
		string word;
		string result;
		string line;
		int lines = 0;

		while (words >> word) {
			if ((int)(line.size() + word.size() + 1)
				> maxLength && !line.empty()) {

				result += line + "\n";
				line = "";
				lines++;

				if (lines >= maxLines) {
					return result + "...";
				}
			}

			if (!line.empty()) {
				line += " ";
			}

			line += word;
		}

		return result + line;
	}

	// Encode film title for the TMDB API URL
	string encodeQuery(const string& text) {
		std::ostringstream encoded;

		for (unsigned char c : text) {
			if (std::isalnum(c) || c == '-' || c == '_' ||
				c == '.' || c == '~') {

				encoded << (char)c;
			}
			else {
				encoded << '%'
						<< std::uppercase
						<< std::hex
						<< std::setw(2)
						<< std::setfill('0')
						<< (int)c
						<< std::nouppercase
						<< std::dec;
			}
		}

		return encoded.str();
	}
}

// SETUP
void ofApp::setup() {
	ofSetWindowTitle("Film Finder");
	ofSetWindowShape(1000, 700);
	ofSetFrameRate(60);

	ofRegisterURLNotification(this);
}

// UPDATE
void ofApp::update() {
}

// DRAW INTERFACE
void ofApp::draw() {
	ofBackground(background);

	// Header
	ofSetColor(header);
	ofDrawRectangle(0, 0, 1000, 105);

	ofSetColor(accent);
	ofDrawBitmapString("FILM FINDER", 50, 43);

	ofSetColor(muted);
	ofDrawBitmapString(
		"Discover your next favourite film", 50, 70
	);

	// Decorative logo
	ofSetColor(purple);
	ofDrawCircle(915, 50, 21);

	ofSetColor(white);
	ofDrawBitmapString("F", 911, 55);

	// Search panel
	ofSetColor(panel);
	ofDrawRectRounded(50, 125, 900, 115, 12);

	ofSetColor(accent);
	ofDrawBitmapString("SEARCH MOVIES", 70, 154);

	// Search input
	ofSetColor(inputBackground);
	ofDrawRectRounded(70, 169, 660, 45, 8);

	if (searchText.empty()) {
		ofSetColor(muted);
		ofDrawBitmapString(
			"Enter a film title...", 86, 197
		);
	}
	else {
		ofSetColor(white);
		ofDrawBitmapString(
			shortenText(searchText, 72), 86, 197
		);
	}

	// Search button hover effect
	bool hovering =
		ofGetMouseX() >= 750 &&
		ofGetMouseX() <= 930 &&
		ofGetMouseY() >= 169 &&
		ofGetMouseY() <= 214;

	if (hovering) {
		ofSetColor(purpleHover);
	}
	else {
		ofSetColor(purple);
	}

	ofDrawRectRounded(750, 169, 180, 45, 8);

	ofSetColor(white);
	ofDrawBitmapString("SEARCH", 814, 197);

	// Search status
	ofSetColor(muted);
	ofDrawBitmapString(
		shortenText(status, 100), 70, 265
	);

	// Results panel
	ofSetColor(panel);
	ofDrawRectRounded(50, 290, 425, 350, 12);

	ofSetColor(accent);
	ofDrawBitmapString("SEARCH RESULTS", 70, 322);

	int visibleResults =
		std::min((int)films.size(), 9);

	ofSetColor(muted);
	ofDrawBitmapString(
		ofToString(visibleResults) + " shown",
		365, 322
	);

	// Display films
	for (int i = 0; i < visibleResults; i++) {
		int rowY = 338 + i * 32;

		// Highlight selected film
		if (selectedFilm == i) {
			ofSetColor(selectedPurple);
			ofDrawRectRounded(
				65, rowY, 395, 29, 6
			);
		}
		else if (
			ofGetMouseX() >= 65 &&
			ofGetMouseX() <= 460 &&
			ofGetMouseY() >= rowY &&
			ofGetMouseY() < rowY + 29
		) {
			ofSetColor(55, 43, 82);
			ofDrawRectRounded(
				65, rowY, 395, 29, 6
			);
		}

		string title = films[i].value(
			"title", string("Unknown")
		);

		string date = films[i].value(
			"release_date", string("")
		);

		string year = "----";

		if (date.size() >= 4) {
			year = date.substr(0, 4);
		}

		ofSetColor(white);
		ofDrawBitmapString(
			shortenText(title, 35),
			77, rowY + 19
		);

		if (selectedFilm == i) {
			ofSetColor(white);
		}
		else {
			ofSetColor(muted);
		}

		ofDrawBitmapString(
			year, 414, rowY + 19
		);
	}

	// Film details panel
	ofSetColor(panel);
	ofDrawRectRounded(495, 290, 455, 350, 12);

	ofSetColor(accent);
	ofDrawBitmapString("FILM DETAILS", 515, 322);

	if (selectedFilm >= 0 &&
		selectedFilm < (int)films.size()) {

		ofJson film = films[selectedFilm];

		string title = film.value(
			"title", string("Unknown")
		);

		string releaseDate = film.value(
			"release_date", string("")
		);

		string overview = film.value(
			"overview", string("")
		);

		if (releaseDate.empty()) {
			releaseDate = "Not available";
		}

		if (overview.empty()) {
			overview = "No plot summary available.";
		}

		// Title
		ofSetColor(white);
		ofDrawBitmapString(
			shortenText(title, 48),
			515, 363
		);

		// Release date
		ofSetColor(muted);
		ofDrawBitmapString(
			"Release date: " + releaseDate,
			515, 397
		);

		// Divider
		ofSetColor(75, 57, 105);
		ofDrawRectangle(515, 417, 410, 1);

		// Plot summary heading
		ofSetColor(accent);
		ofDrawBitmapString(
			"PLOT SUMMARY", 515, 447
		);

		// Plot summary text
		ofSetColor(white);
		ofDrawBitmapString(
			wrapText(overview, 48, 9),
			515, 473
		);
	}
	else {
		ofSetColor(muted);
		ofDrawBitmapString(
			"Select a film to view its details.",
			515, 380
		);
	}

	// Footer
	ofSetColor(muted);
	ofDrawBitmapString(
		"Film data provided by TMDB",
		50, 676
	);
}

// KEYBOARD INPUT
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

// MOUSE INPUT
void ofApp::mousePressed(int x, int y, int button) {

	// Search button
	if (x >= 750 && x <= 930 &&
		y >= 169 && y <= 214) {

		searchFilms();
		return;
	}

	// Select film from results
	int visibleResults =
		std::min((int)films.size(), 9);

	for (int i = 0; i < visibleResults; i++) {
		int rowY = 338 + i * 32;

		if (x >= 65 && x <= 460 &&
			y >= rowY && y < rowY + 29) {

			selectedFilm = i;
			return;
		}
	}
}

// SEARCH TMDB API
void ofApp::searchFilms() {
	if (searching) {
		return;
	}

	if (searchText.empty()) {
		status = "Please enter a film title.";
		return;
	}

	if (apiKey.empty()) {
		status = "Please configure your TMDB API key.";
		return;
	}

	searching = true;
	status = "Searching for films...";

	films = ofJson::array();
	selectedFilm = -1;

	string url =
		"https://api.themoviedb.org/3/search/movie"
		"?api_key=" + apiKey +
		"&query=" + encodeQuery(searchText);

	// Async request prevents the application freezing
	ofLoadURLAsync(url, "filmSearch");
}

// HANDLE API RESPONSE
void ofApp::urlResponse(ofHttpResponse &response) {
	if (response.request.name != "filmSearch") {
		return;
	}

	searching = false;

	if (response.status != 200) {
		status = "API error: " +
				 ofToString(response.status);
		return;
	}

	try {
		ofJson data =
			ofJson::parse(response.data.getText());

		if (data.contains("results") &&
			data["results"].is_array()) {

			films = data["results"];

			if (films.empty()) {
				status =
					"No films found. Try another title.";
			}
			else {
				status =
					ofToString(films.size()) +
					" films found. Click a result for details.";
			}
		}
		else {
			status = "Unexpected response from TMDB.";
		}
	}
	catch (...) {
		status = "Unable to read film information.";
	}
}









