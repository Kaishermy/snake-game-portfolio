#include "Classes.h"
#include <iostream>

Sounds::Sounds() {
	if (!scoreBuffer.loadFromFile("C:/Users/kaish/Music/SoundEffects/8BitBeep.wav")) {
		std::cout << "Sound failed to load." << std::endl;
	}
	scoreSound.setBuffer(scoreBuffer);

	//Create lose sound
	if (!loseBuffer.loadFromFile("C:/Users/kaish/Music/SoundEffects/8BitLose.wav")) {
		std::cout << "Sound failed to load." << std::endl;
	}
	loseSound.setBuffer(loseBuffer);
	loseSound.setVolume(50.f);
}

void Sounds::playScoreSound() {
	scoreSound.play();
}

void Sounds::playLoseSound() {
	loseSound.play();
}