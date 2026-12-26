#include "ofApp.h"
#include <algorithm> // Provides functions such as std::main()
#include <cctype> // Checks charachter types
#include <iomanip> // Formats values for URL encoding
#include <sstream> // Processes and formats strings

// =====================================
// FILM FINDER - PASTEL CINEMA THEME
// =====================================

// Keep interface settings and helper functions within this file
namespace {

	// Colour palette
	// Define the pastel colours used throughout the interface.
	// Keeping them together makes the design easier to change.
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

		// True only if all four fonts loaded successfully
		fontsLoaded = a && b && c && d;
	}

	// Display text using the selected font
	// Use the default font if custome fonts fail to load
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

	// Shorten long film titles so the fit inside the interface
	string shortenText(const string& text, int limit) {
		if ((int)text.size() <= limit) {
			return text;
		}
		
		// Otherwise, shorten it and add three dots.
		return text.substr(0, limit - 3) + "...";
	}

	// Wrap plot summary into readable lines.
	string wrapText(const string& text,
					int maxCharacters,
					int maxLines) {

		// Split the film overview into shorter lines.
		// Limit the number of lines to fit the details panel.
		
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
 
		// Convert special characters in the search text
		// into a format that can safely be used in an API URL.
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

	// Set the title displayed at the top of the window
	ofSetWindowTitle("Film Finder");
	
	// Set the application window width and height
	ofSetWindowShape(1100, 750);
	
	// Set the target frame rate to 60 frames per second
	ofSetFrameRate(60);
	
	// Set the background to our pastel colour
	ofSetBackgroundColor(background);

	// Load the fonts used throughout the interface
	loadFonts();

	// Register the application to recieve API responses.
	ofRegisterURLNotification(this);
	
	apiKey = ofBufferFromFile("api_key.txt").getText();
	apiKey.erase(apiKey.find_last_not_of(" \n\r\t") + 1);
}

// =====================================
// UPDATE
// =====================================

// Called repeatedly by openFrameworks
// No continuous calculations are required in the application
void ofApp::update() {
}

// =====================================
// DRAW
// =====================================

void ofApp::draw() {

	// Clear the window using the pastel background colour
	ofBackground(background);

	// HEADER
	// Draw the white header area
	ofSetColor(white);
	ofDrawRectangle(0, 0, 1100, 115);

	// Display application heading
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

	// Display the search section heading.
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
	// Check whether the mouse pointer is inside the Search button.
	bool hovering =
		ofGetMouseX() >= 825 &&
		ofGetMouseX() <= 1030 &&
		ofGetMouseY() >= 192 &&
		ofGetMouseY() <= 245;

	// Button shadow
	ofSetColor(220, 190, 208, 80);
	ofDrawRectRounded(828, 197, 202, 53, 13);

	// Use darker pink when the mouse is hovering
	ofSetColor(hovering ? pinkHover : pink);
	
	// Draw the rounded Search button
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

	
	// Display a maximum of eight film results
	int visibleResults =
		std::min((int)films.size(), 8);

	// Loop through the film results
	for (int i = 0; i < visibleResults; i++) {

		// Calculate the vertical position of each result
		int rowY = 375 + i * 37;

		// check whether this film is currently selected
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

	// Check if valid film has been selected
	if (selectedFilm >= 0 &&
		selectedFilm < (int)films.size()) {

		// Retrieve the selected film from the JSON array
		ofJson film = films[selectedFilm];

		// Extract the film information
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

	// Remove the last character when Backspace is pressed.
	if (key == OF_KEY_BACKSPACE) {

		
		// Only remove a character if the text is not empty
		if (!searchText.empty()) {
			searchText.pop_back();
		}
	}
	
	// Start searching when Enter is pressed.
	else if (key == OF_KEY_RETURN) {
		searchFilms();
	}
	
	// Accept printable ASCII characters
	else if (key >= 32 && key <= 126) {

		
		//Limit the search text to 50 characters
		if (searchText.size() < 50) {
			searchText += (char)key;
		}
	}
}

// =====================================
// MOUSE
// =====================================

void ofApp::mousePressed(int x, int y, int button) {

	// Check whether the Search button was clicked
	if (x >= 825 && x <= 1030 &&
		y >= 192 && y <= 245) {

		// Start the film search
		searchFilms();
		return;
	}

	// Limit the displayed results to eight films
	int visibleResults =
		std::min((int)films.size(), 8);

	
	//Check each film result to see which was clicked
	for (int i = 0; i < visibleResults; i++) {

		// Calculate the vertical position of the film card
		int rowY = 375 + i * 37;

		// Check whether the click is inside this film card
		if (x >= 65 && x <= 495 &&
			y >= rowY && y < rowY + 33) {

			// Store the selected film's index
			selectedFilm = i;
			return;
		}
	}
}

// =====================================
// TMDB SEARCH
// =====================================

void ofApp::searchFilms() {

	// Prevent another request while a search is running.
	if (searching) {
		return;
	}

	// Check that the user entered a film title.
	if (searchText.empty()) {
		status = "Please enter a film title.";
		return;
	}

	// Check that the TMDB API key is configured.
	if (apiKey.empty()) {
		status = "Please configure your TMDB API key.";
		return;
	}

	// Mark the search as active.
	searching = true;
	status = "Searching for films...";

	// Clear previous results and selection.
	films = ofJson::array();
	selectedFilm = -1;

	// Build the TMDB search URL.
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

	// Ignore responses that do not belong to our film search.
	if (response.request.name != "filmSearch") {
		return;
	}

	// The request has finished.
	searching = false;

	// Check whether the HTTP request was successful.
	if (response.status != 200) {
		status = "API error: " +
				 ofToString(response.status);
		return;
	}

	try {

		// Convert the response text into JSON data.
		ofJson data =
			ofJson::parse(response.data.getText());

		// Check that the response contains a results array.
		if (data.contains("results") &&
			data["results"].is_array()) {

			// Store the returned films
			films = data["results"];

			// Check whether any films were found
			if (films.empty()) {
				status =
					"No films found. Try another title.";
			}
			else {
				
				// Display the number of returned films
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
		
		// Handle errors when reading JSON response
		status =
			"Unable to read film information.";
	}
}










