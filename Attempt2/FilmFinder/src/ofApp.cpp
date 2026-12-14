#include "ofApp.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

// =====================================
// FILM FINDER - PASTEL CINEMA THEME
// =====================================

namespace {

	// Colour palette
	const ofColor background(245, 247, 255);
	const ofColor panel(232, 242, 255);
	const ofColor babyBlue(184, 220, 255);
	const ofColor blue(107, 156, 216);
	const ofColor pink(245, 169, 206);
	const ofColor pinkHover(235, 145, 190);
	const ofColor selectedPink(250, 217, 234);
	const ofColor darkText(73, 63, 90);
	const ofColor mutedText(104, 117, 142);
	const ofColor white(255, 255, 255);

	// Use the built-in macOS Helvetica font.
	// No additional font downloads are needed.
	ofTrueTypeFont headingFont;
	ofTrueTypeFont titleFont;
	ofTrueTypeFont bodyFont;
	ofTrueTypeFont smallFont;

	bool fontsLoaded = false;

	void loadFonts() {
		string fontPath =
			"/System/Library/Fonts/Helvetica.ttc";

		bool a = headingFont.load(fontPath, 30, true, true);
		bool b = titleFont.load(fontPath, 19, true, true);
		bool c = bodyFont.load(fontPath, 15, true, true);
		bool d = smallFont.load(fontPath, 12, true, true);

		fontsLoaded = a && b && c && d;
	}

	// Draw readable text, with a fallback font.
	void drawText(ofTrueTypeFont& font,
				  const string& text,
				  float x, float y) {
		if (fontsLoaded) {
			font.drawString(text, x, y);
		} else {
			ofDrawBitmapString(text, x, y);
		}
	}

	// Shorten text to fit in smaller areas.
	string shortenText(const string& text, int limit) {
		if ((int)text.size() <= limit) {
			return text;
		}

		return text.substr(0, limit - 3) + "...";
	}

	// Wrap plot summary into readable lines.
	string wrapText(const string& text,
					int maxCharacters,
					int maxLines) {

		std::istringstream words(text);
		string word;
		string line;
		string result;

		int lineCount = 0;

		while (words >> word) {
			if ((int)(line.size() + word.size() + 1)
				> maxCharacters && !line.empty()) {

				result += line + "\n";
				line = "";
				lineCount++;

				if (lineCount >= maxLines) {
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

	// Encode film names for the TMDB API.
	string encodeQuery(const string& text) {
		std::ostringstream encoded;

		for (unsigned char c : text) {
			if (std::isalnum(c) ||
				c == '-' || c == '_' ||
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

// =====================================
// SETUP
// =====================================

void ofApp::setup() {

	ofSetWindowTitle("Film Finder");
	ofSetWindowShape(1100, 750);
	ofSetFrameRate(60);
	ofSetBackgroundColor(background);

	loadFonts();

	ofRegisterURLNotification(this);
}

// =====================================
// UPDATE
// =====================================

void ofApp::update() {
}

// =====================================
// DRAW
// =====================================

void ofApp::draw() {

	ofBackground(background);

	// HEADER
	ofSetColor(white);
	ofDrawRectangle(0, 0, 1100, 115);

	ofSetColor(blue);
	drawText(headingFont, "FILM", 55, 65);

	ofSetColor(pinkHover);
	drawText(headingFont, "FINDER", 155, 65);

	ofSetColor(mutedText);
	drawText(smallFont,
			 "Discover your next favourite film",
			 57, 91);

	// Decorative circles
	ofSetColor(babyBlue);
	ofDrawCircle(1000, 52, 26);

	ofSetColor(pink);
	ofDrawCircle(1030, 67, 18);

	// SEARCH PANEL
	ofSetColor(panel);
	ofDrawRectRounded(45, 135, 1010, 135, 18);

	ofSetColor(blue);
	drawText(titleFont, "SEARCH MOVIES", 70, 174);

	// Input field
	ofSetColor(white);
	ofDrawRectRounded(70, 192, 735, 53, 12);

	// Search icon
	ofNoFill();
	ofSetColor(blue);
	ofSetLineWidth(2);
	ofDrawCircle(97, 216, 8);
	ofDrawLine(103, 222, 110, 229);
	ofFill();

	if (searchText.empty()) {
		ofSetColor(mutedText);
		drawText(bodyFont,
				 "Search for a film...",
				 125, 225);
	}
	else {
		ofSetColor(darkText);
		drawText(bodyFont,
				 shortenText(searchText, 58),
				 125, 225);
	}

	// SEARCH BUTTON
	bool hovering =
		ofGetMouseX() >= 825 &&
		ofGetMouseX() <= 1030 &&
		ofGetMouseY() >= 192 &&
		ofGetMouseY() <= 245;

	// Button shadow
	ofSetColor(220, 190, 208, 80);
	ofDrawRectRounded(828, 197, 202, 53, 13);

	ofSetColor(hovering ? pinkHover : pink);
	ofDrawRectRounded(825, 192, 205, 53, 13);

	ofSetColor(darkText);
	drawText(titleFont, "Search", 891, 226);

	// STATUS
	ofSetColor(mutedText);
	drawText(smallFont,
			 shortenText(status, 100),
			 65, 301);

	// RESULTS PANEL
	ofSetColor(panel);
	ofDrawRectRounded(45, 320, 470, 370, 18);

	ofSetColor(blue);
	drawText(titleFont, "SEARCH RESULTS", 70, 356);

	int visibleResults =
		std::min((int)films.size(), 8);

	// Film result cards
	for (int i = 0; i < visibleResults; i++) {

		int rowY = 375 + i * 37;

		bool selected = (selectedFilm == i);

		bool rowHover =
			ofGetMouseX() >= 65 &&
			ofGetMouseX() <= 495 &&
			ofGetMouseY() >= rowY &&
			ofGetMouseY() < rowY + 33;

		if (selected) {
			ofSetColor(selectedPink);
		}
		else if (rowHover) {
			ofSetColor(222, 233, 251);
		}
		else {
			ofSetColor(white);
		}

		ofDrawRectRounded(
			65, rowY, 430, 33, 9
		);

		// Selected indicator
		if (selected) {
			ofSetColor(pinkHover);
			ofDrawRectRounded(
				65, rowY, 5, 33, 2
			);
		}

		string filmTitle =
			films[i].value(
				"title", string("Unknown")
			);

		string date =
			films[i].value(
				"release_date", string("")
			);

		string year = "----";

		if (date.size() >= 4) {
			year = date.substr(0, 4);
		}

		ofSetColor(darkText);
		drawText(smallFont,
				 shortenText(filmTitle, 37),
				 80, rowY + 22);

		ofSetColor(mutedText);
		drawText(smallFont,
				 year, 445, rowY + 22);
	}

	// DETAILS PANEL
	ofSetColor(panel);
	ofDrawRectRounded(535, 320, 520, 370, 18);

	ofSetColor(blue);
	drawText(titleFont,
			 "FILM DETAILS", 560, 356);

	if (selectedFilm >= 0 &&
		selectedFilm < (int)films.size()) {

		ofJson film = films[selectedFilm];

		string filmTitle =
			film.value(
				"title", string("Unknown")
			);

		string releaseDate =
			film.value(
				"release_date", string("")
			);

		string overview =
			film.value(
				"overview", string("")
			);

		if (releaseDate.empty()) {
			releaseDate = "Not available";
		}

		if (overview.empty()) {
			overview = "No plot summary available.";
		}

		// Film title
		ofSetColor(darkText);
		drawText(titleFont,
				 shortenText(filmTitle, 43),
				 560, 405);

		// Release date
		ofSetColor(pinkHover);
		drawText(bodyFont,
				 "Release: " + releaseDate,
				 560, 440);

		// Divider
		ofSetColor(babyBlue);
		ofDrawRectangle(560, 460, 465, 2);

		// Summary heading
		ofSetColor(blue);
		drawText(titleFont,
				 "PLOT SUMMARY", 560, 497);

		// Plot summary
		ofSetColor(darkText);
		drawText(bodyFont,
				 wrapText(overview, 49, 8),
				 560, 529);
	}
	else {
		ofSetColor(mutedText);
		drawText(bodyFont,
				 "Select a film to see its details.",
				 560, 420);
	}

	// FOOTER
	ofSetColor(mutedText);
	drawText(smallFont,
			 "Film data provided by TMDB",
			 45, 725);
}

// =====================================
// KEYBOARD
// =====================================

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

// =====================================
// MOUSE
// =====================================

void ofApp::mousePressed(int x, int y, int button) {

	// Search button
	if (x >= 825 && x <= 1030 &&
		y >= 192 && y <= 245) {

		searchFilms();
		return;
	}

	// Select a film result
	int visibleResults =
		std::min((int)films.size(), 8);

	for (int i = 0; i < visibleResults; i++) {

		int rowY = 375 + i * 37;

		if (x >= 65 && x <= 495 &&
			y >= rowY && y < rowY + 33) {

			selectedFilm = i;
			return;
		}
	}
}

// =====================================
// TMDB SEARCH
// =====================================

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

	// Async request prevents freezing
	ofLoadURLAsync(url, "filmSearch");
}

// =====================================
// API RESPONSE
// =====================================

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
					" films found. Select one for details.";
			}
		}
		else {
			status =
				"Unexpected response from TMDB.";
		}
	}
	catch (...) {
		status =
			"Unable to read film information.";
	}
}










