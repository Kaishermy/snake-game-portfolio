#include "Classes.h"
#include <fstream>

GameMode::GameMode(sf::RenderWindow& newWindow, sf::Font &newFont, sf::Text &newText) :
	window(newWindow),
	snakeHead(sf::Color(0, 255, 0), 0),
	apple(sf::Color(255, 0, 0), 0),
	B_Restart(sf::Vector2f(window.getSize().x / 2, (window.getSize().y / 2) + 50),
		sf::Vector2f(200, 50), "Restart"),
	playBG(sf::Vector2f(1075, 1075)),
	newSquareColor(sf::Color(0, 255, 0)) {

	readSaveFile();

	//Object setup
	squares.push_back(&snakeHead);
	snakeHead.setRandomPos();
	apple.setRandomPos();
	prevHeadDirection = std::unique_ptr<Square>(new Square);

	//Play area background setup
	playBG.setFillColor(sf::Color::Black);
	playBG.setPosition(sf::Vector2f((1920 - 1075) / 2, (1080 - 1075) / 2));

	//Text and font creation
	font = &newFont;
	gameOverText = sf::Text("Game Over!", *font, 50);
	gameOverText = centerText(gameOverText, window);
	gameOverText.move(sf::Vector2f(0, -50));
	cornerText = &newText;

	frameCounter = 0;
	score = 0;
	numCorners = 0;
	velocity = 6.25;
	haveLost = 0;
	firstLoseFrameDone = 0;
}

//Reads the save text file and sets the high scores accordingly
void GameMode::readSaveFile() {
	std::fstream oldFile;
	oldFile.open("snakeInfo.txt");

	HS_Classic = "0", HS_Escalation = "0", HS_Roguelite = "0";

	if (oldFile.is_open()) {
		std::getline(oldFile, HS_Classic);
		std::getline(oldFile, HS_Escalation);
		std::getline(oldFile, HS_Roguelite);
		oldFile.close();
	}
	else {
		std::cout << "File not found. Values defaulted to 0." << std::endl;
	}
}

//Center the given text in the given window
sf::Text GameMode::centerText(sf::Text text, sf::RenderWindow& window) {
	sf::Vector2f center = text.getGlobalBounds().getSize() / 2.f;
	sf::Vector2f localBounds = center + text.getLocalBounds().getPosition();
	sf::Vector2f rounded = sf::Vector2f(std::round(localBounds.x), std::roundf(localBounds.y));
	text.setOrigin(rounded);
	text.setPosition(sf::Vector2f(window.getSize() / 2u));

	return text;
}

//Helper function for moveSquares
void GameMode::fourthFrameLogic(int i) {
	//Recalculates the distance between two subsequent squares
	//This creates the goalpost that the tween frames are trying to reach
	squares.at(i)->setPosDiff(squares.at(i)->getPos().x - squares.at(i - 1)->getPos().x,
		squares.at(i)->getPos().y - squares.at(i - 1)->getPos().y);

	//Places squares at corners so that they appear smooth
	//Corners are detected when two subsequent squares have different directions
	if (squares.at(i)->currDirection != squares.at(i - 1)->currDirection) {
		numCorners++;

		if (numCorners > cornerSquares.size()) {
			Square* newSquare = new Square(newSquareColor, 0);
			cornerSquares.push_back(newSquare);
		}
		cornerSquares.at(numCorners - 1)->setPos(squares.at(i - 1)->getPos());
	}

	//Direction shift
	squares.at(i)->currDirection = squares.at(i - 1)->currDirection;
}

//Shifts each square's direction to the one behind it and moves squares towards the one in front of them
//Starts from the last position and works towards the front
//REMEMBER: This deals with a single frame at a time
void GameMode::moveSquares(bool isFourthFrame) {

	//Reset number of corners ONCE upon reaching every fourth frame
	//Applies to the whole snake, thus it isn't placed in the loop
	//This does not result in any changes to the vector storing corner squares
	if (isFourthFrame) {
		numCorners = 0;
	}

	for (int i = squares.size() - 1; i > 0; i--) {

		//Fourth frame logic that applies to each square individually
		if (isFourthFrame) {
			fourthFrameLogic(i);
		}

		//If the current square is to the right of its predecessor, move it left
		if (squares.at(i)->getPosDiff().x > 0) {
			squares.at(i)->setPos(squares.at(i)->getPos().x - velocity, squares.at(i)->getPos().y);
		}
		//If the current square is to the left of its predecessor, move it right
		else if (squares.at(i)->getPosDiff().x < 0) {
			squares.at(i)->setPos(squares.at(i)->getPos().x + velocity, squares.at(i)->getPos().y);
		}
		//If the current square is below its predecessor, move it up
		else if (squares.at(i)->getPosDiff().y > 0) {
			squares.at(i)->setPos(squares.at(i)->getPos().x, squares.at(i)->getPos().y - velocity);
		}
		//If the current square is above its predecessor, move it down
		else if (squares.at(i)->getPosDiff().y < 0) {
			squares.at(i)->setPos(squares.at(i)->getPos().x, squares.at(i)->getPos().y + velocity);
		}
	}

	//Move any unused corner squares this frame offscreen
	for (int i = cornerSquares.size() - 1; i >= numCorners; i--) {
		cornerSquares.at(i)->setPos(-25, 0);
	}

	//Passively move snake towards the current direction of the head
	switch (snakeHead.currDirection) {
		case Square::Directions::up:
			snakeHead.setPos(snakeHead.getPos().x, snakeHead.getPos().y - velocity);
			break;
		case Square::Directions::left:
			snakeHead.setPos(snakeHead.getPos().x - velocity, snakeHead.getPos().y);
			break;
		case Square::Directions::down:
			snakeHead.setPos(snakeHead.getPos().x, snakeHead.getPos().y + velocity);
			break;
		case Square::Directions::right:
			snakeHead.setPos(snakeHead.getPos().x + velocity, snakeHead.getPos().y);
			break;
		default:
			break;
	}
}

//Add a square to the back of the snake
void GameMode::addSquare() {
	//newSquare is declared dynamically so that it persists outside of the function
	Square* newSquare = new Square(newSquareColor, 0);

	//Stores the position of the previous Square in the vector
	sf::Vector2f prevSquarePos = squares.at(squares.size() - 1)->getPos();

	squares.push_back(newSquare);

	//Place the new square directly behind the previously last square in the snake
	switch (squares.at(squares.size() - 2)->currDirection) {
		case Square::Directions::up:
			newSquare->setPos(prevSquarePos.x, prevSquarePos.y + 25.f);
			break;
		case Square::Directions::left:
			newSquare->setPos(prevSquarePos.x + 25.f, prevSquarePos.y);
			break;
		case Square::Directions::down:
			newSquare->setPos(prevSquarePos.x, prevSquarePos.y - 25.f);
			break;
		case Square::Directions::right:
			newSquare->setPos(prevSquarePos.x - 25.f, prevSquarePos.y);
			break;
		default:
			break;
	}
}

//If we have 2 squares, flipping the direction will end the game
//This has to be done because intersection detection doesn't work with the first two squares
void GameMode::hasDirectionFlipped() {
	if (squares.size() == 2) {
		if (prevHeadDirection->currDirection == Square::Directions::up &&
			snakeHead.currDirection == Square::Directions::down) {
			haveLost = 1;
		}
		else if (prevHeadDirection->currDirection == Square::Directions::down &&
			snakeHead.currDirection == Square::Directions::up) {
			haveLost = 1;
		}
		else if (prevHeadDirection->currDirection == Square::Directions::left &&
			snakeHead.currDirection == Square::Directions::right) {
			haveLost = 1;
		}
		else if (prevHeadDirection->currDirection == Square::Directions::right &&
			snakeHead.currDirection == Square::Directions::left) {
			haveLost = 1;
		}
	}
	else if (squares.size() > 2) {
		prevHeadDirection.reset();	//Free memory
	}
}

//Check if the snake head hits any part of its body
void GameMode::hasHitSelf() {
	for (int i = 1; i < squares.size(); i++) {
		if (snakeHead.getRect().getGlobalBounds().intersects(squares.at(i)->getRect().getGlobalBounds())) {
			haveLost = 1;
			break;
		}
	}
}

//Render all squares except for phantom
void GameMode::renderNextFrame() {
	window.clear(sf::Color(0, 8, 20));

	window.draw(playBG);
	window.draw(apple.getRect());
	window.draw(*cornerText);
	for (int i = 0; i < squares.size(); i++) {
		window.draw(squares.at(i)->getRect());
		if (i < cornerSquares.size()) {
			window.draw(cornerSquares.at(i)->getRect());
		}
	}

	window.display();
}

//The sequence that runs when the game ends
//Returns true if the restart button is clicked and false otherwise
bool GameMode::lossRoutine(std::string highScore) {
	if (!firstLoseFrameDone) {
		gameSounds.playLoseSound();

		scoreText = sf::Text("Score: " + std::to_string(score) +
			" | High Score: " + highScore, *font, 40);
		scoreText = centerText(scoreText, window);

		firstLoseFrameDone = 1;
	}

	B_Restart.update(event, window);

	window.clear(sf::Color(0, 8, 20));
	window.draw(gameOverText);
	window.draw(scoreText);
	window.draw(*cornerText);
	window.draw(B_Restart.getButton());
	window.draw(B_Restart.getText());

	window.display();

	return B_Restart.buttonState == Button::clicked;
}

//Save the high score to the file
void GameMode::saveScore(std::string &highScore) {
	if (score > std::stoi(highScore)) {
		highScore = std::to_string(score);
	}

	//Write to save file
	std::ofstream newFile("SnakeInfo.txt");

	newFile << HS_Classic << std::endl;
	newFile << HS_Escalation << std::endl;
	newFile << HS_Roguelite;

	newFile.close();
}