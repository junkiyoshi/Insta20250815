#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openFrameworks");

	ofBackground(39);
	ofSetCircleResolution(60);

	ofFbo fbo;
	fbo.allocate(ofGetWidth(), ofGetHeight());
	fbo.begin();
	ofTranslate(ofGetWindowSize() * 0.5);
	ofClear(0);

	ofDrawCircle(glm::vec2(), 200);

	fbo.end();
	auto span = 10;
	ofPixels pixels;
	fbo.readToPixels(pixels);
	for (int x = 0; x < 720; x += span) {

		for (int y = 0; y < 720; y += span) {

			ofColor color = pixels.getColor(x, y);
			if (color != ofColor(0, 0)) {

				this->location_list.push_back(glm::vec3(x, y, 0) - ofGetWindowSize() * 0.5);
			}
		}
	}

}

//--------------------------------------------------------------
void ofApp::update() {

	ofSeedRandom(39);
}

//--------------------------------------------------------------
void ofApp::draw() {

	ofTranslate(ofGetWindowSize() * 0.5);

	if (ofGetFrameNum() % 50 > 9) {

		int span = 10;
		auto noise_seed = glm::vec2(ofRandom(1000), ofRandom(1000));
		for (auto& location : this->location_list) {

			auto x = location.x;
			auto y = location.y;

			auto p = ofGetFrameNum() % 50;
			auto next_p = (ofGetFrameNum() + 1) % 50;

			auto param = p < 10 ? 0 : p < 25 ? ofMap(p, 10, 25, 0, 1) : p < 40 ? 1 : ofMap(p, 40, 50, 1, 0);
			auto next_param = next_p < 10 ? 0 : next_p < 25 ? ofMap(next_p, 10, 25, 0, 1) : next_p < 40 ? 1 : ofMap(next_p, 40, 50, 1, 0);

			auto param_x = ofMap(ofNoise(noise_seed.x, x * 0.015, y * 0.015, ofGetFrameNum() * 0.025), 0, 1, span * -20, span * 20) * param;
			auto param_y = ofMap(ofNoise(noise_seed.y, x * 0.015, y * 0.015, ofGetFrameNum() * 0.025), 0, 1, span * -20, span * 20) * param;

			auto next_param_x = ofMap(ofNoise(noise_seed.x, x * 0.015, y * 0.015, (ofGetFrameNum() + 1) * 0.025), 0, 1, span * -20, span * 20) * next_param;
			auto next_param_y = ofMap(ofNoise(noise_seed.y, x * 0.015, y * 0.015, (ofGetFrameNum() + 1) * 0.025), 0, 1, span * -20, span * 20) * next_param;

			ofSetColor(39);
			ofFill();
			ofDrawCircle(x + param_x, y + param_y, span * 0.3);

			ofSetColor(239);
			ofNoFill();
			ofDrawCircle(x + param_x, y + param_y, span * 0.3);
		}
	}
	else {

		ofSetColor(39);
		ofFill();
		ofDrawCircle(glm::vec2(), 200);

		ofSetColor(239);
		ofNoFill(); 
		ofDrawCircle(glm::vec2(), 200);
	}

	/*
	int start = 50;
	if (ofGetFrameNum() > start) {

		ostringstream os;
		os << setw(4) << setfill('0') << ofGetFrameNum() - start;
		ofImage image;
		image.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
		image.saveImage("image/cap/img_" + os.str() + ".jpg");
		if (ofGetFrameNum() - start >= 25 * 20) {

			std::exit(1);
		}
	}
	*/
}

//--------------------------------------------------------------
void ofApp::draw_arrow(glm::vec2 location, glm::vec2 next_location, float size, ofColor fill_color, ofColor no_fill_color) {

	auto angle = std::atan2(next_location.y - location.y, next_location.x - location.x);

	ofSetColor(fill_color);
	ofFill();
	ofBeginShape();
	ofVertex(glm::vec2(size * 0.8 * cos(angle), size * 0.8 * sin(angle)) + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle + PI * 0.5), size * 0.5 * sin(angle + PI * 0.5)) + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle - PI * 0.5), size * 0.5 * sin(angle - PI * 0.5)) + location);
	ofEndShape(true);

	ofBeginShape();
	ofVertex(glm::vec2(size * 0.5 * cos(angle + PI * 0.5), size * 0.5 * sin(angle + PI * 0.5)) * 0.25 + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle + PI * 0.5), size * 0.5 * sin(angle + PI * 0.5)) * 0.25 - glm::vec2(size * cos(angle), size * sin(angle)) * 0.5 + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle - PI * 0.5), size * 0.5 * sin(angle - PI * 0.5)) * 0.25 - glm::vec2(size * cos(angle), size * sin(angle)) * 0.5 + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle - PI * 0.5), size * 0.5 * sin(angle - PI * 0.5)) * 0.25 + location);
	ofEndShape(true);

	ofSetColor(no_fill_color);
	ofNoFill();
	ofBeginShape();
	ofVertex(glm::vec2(size * 0.5 * cos(angle + PI * 0.5), size * 0.5 * sin(angle + PI * 0.5)) * 0.25 + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle + PI * 0.5), size * 0.5 * sin(angle + PI * 0.5)) + location);
	ofVertex(glm::vec2(size * 0.8 * cos(angle), size * 0.8 * sin(angle)) + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle - PI * 0.5), size * 0.5 * sin(angle - PI * 0.5)) + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle - PI * 0.5), size * 0.5 * sin(angle - PI * 0.5)) * 0.25 + location);
	ofEndShape();

	ofBeginShape();
	ofVertex(glm::vec2(size * 0.5 * cos(angle + PI * 0.5), size * 0.5 * sin(angle + PI * 0.5)) * 0.25 + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle + PI * 0.5), size * 0.5 * sin(angle + PI * 0.5)) * 0.25 - glm::vec2(size * cos(angle), size * sin(angle)) * 0.5 + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle - PI * 0.5), size * 0.5 * sin(angle - PI * 0.5)) * 0.25 - glm::vec2(size * cos(angle), size * sin(angle)) * 0.5 + location);
	ofVertex(glm::vec2(size * 0.5 * cos(angle - PI * 0.5), size * 0.5 * sin(angle - PI * 0.5)) * 0.25 + location);
	ofEndShape();
}

//--------------------------------------------------------------
int main() {

	ofSetupOpenGL(720, 720, OF_WINDOW);
	ofRunApp(new ofApp());
}