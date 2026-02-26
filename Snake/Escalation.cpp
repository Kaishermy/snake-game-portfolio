#include "Classes.h"

//Classic Snake, except each time a point is gained, the snake speeds up

void Escalation::gameLoop() {
	int frameRate = 45;

	while (window.isOpen()) {
		window.setFramerateLimit(frameRate);

		moveSquares(frameCounter % 4 == 0);

		//Check if the snake head is in bounds
		if (!snakeHead.isInBounds()) {
			haveLost = 1;
		}

		if (!haveLost) {
			frameCounter++;

			//Only allow input and collision detection every fourth frame
			//This allows us to render the snake moving smoothly and slowly without sporatic movement
			//This has the same result as running the game at 15 fps, but the extra frames smooth it out
			if (frameCounter % 4 != 0) {
				renderNextFrame();
				continue;
			}

			frameCounter = 0;	//Prevents overflow
		}

		//Set the direction of the phantom square to the head's direction from the last loop
		if (squares.size() == 2) {
			prevHeadDirection->currDirection = snakeHead.currDirection;
		}

		while (window.pollEvent(event)) {
			switch (event.type) {
				case sf::Event::Closed:
					window.close();
					break;
				case sf::Event::KeyPressed:
					switch (event.key.code) {

						//Movement keys--------------------------------------------------------------

						case sf::Keyboard::W:
							snakeHead.currDirection = Square::Directions::up;
							break;
						case sf::Keyboard::A:
							snakeHead.currDirection = Square::Directions::left;
							break;
						case sf::Keyboard::S:
							snakeHead.currDirection = Square::Directions::down;
							break;
						case sf::Keyboard::D:
							snakeHead.currDirection = Square::Directions::right;
							break;

							//Movement keys--------------------------------------------------------------

						case sf::Keyboard::Escape:
							window.close();
							break;
					}
					break;
				default:
					break;
			}
		}

		hasDirectionFlipped();

		//Point scoring routine
		//Increments the score, plays sound, moves the apple, and adds a square to the back
		if (snakeHead.getRect().getGlobalBounds().intersects(apple.getRect().getGlobalBounds())) {
			score++;
			frameRate++;	//Speed up game

			gameSounds.playScoreSound();
			apple.setRandomPos();

			//Check each snake square and move the apple if it intersects any of them
			for (int i = 0; i < squares.size(); i++) {
				if (squares.at(i)->getRect().getGlobalBounds().intersects(apple.getRect().getGlobalBounds())) {
					std::cout << "Apple inside snake. Moving..." << std::endl;	//Debug
					apple.setRandomPos();

					//Restart loop in case the apple moves inside an already-checked position
					i = 0;
				}
			}

			addSquare();
			changeColor(frameRate);
		}

		hasHitSelf();

		//Render the next gameplay frame if the game hasn't ended
		if (!haveLost) {
			renderNextFrame();
			continue;
		}

		if (lossRoutine(HS_Escalation)) {
			break;
		}
	}

	saveScore(HS_Escalation);
}

//Change the color of the snake based on the current speed/FPS
void Escalation::changeColor(int frameRate) {
	if (frameRate >= 60 && frameRate < 70) {
		for (int i = 0; i < squares.size(); i++) {
			squares.at(i)->setColor(sf::Color(178, 255, 102));
			if (i < cornerSquares.size()) {
				cornerSquares.at(i)->setColor(sf::Color(178, 255, 102));
			}
		}
		newSquareColor = sf::Color(178, 255, 102);
	}
	else if (frameRate >= 70 && frameRate < 80) {
		for (int i = 0; i < squares.size(); i++) {
			squares.at(i)->setColor(sf::Color(255, 255, 50));
			if (i < cornerSquares.size()) {
				cornerSquares.at(i)->setColor(sf::Color(255, 255, 50));
			}
		}
		newSquareColor = sf::Color(255, 255, 50);
	}
	else if (frameRate >= 80 && frameRate < 90) {
		for (int i = 0; i < squares.size(); i++) {
			squares.at(i)->setColor(sf::Color(255, 155, 50));
			if (i < cornerSquares.size()) {
				cornerSquares.at(i)->setColor(sf::Color(255, 155, 50));
			}
		}
		newSquareColor = sf::Color(255, 155, 50);
	}
	else if (frameRate >= 90) {
		for (int i = 0; i < squares.size(); i++) {
			squares.at(i)->setColor(sf::Color(255, 0, 0));
			if (i < cornerSquares.size()) {
				cornerSquares.at(i)->setColor(sf::Color(255, 0, 0));
			}
		}
		newSquareColor = sf::Color(255, 0, 0);
	}
}