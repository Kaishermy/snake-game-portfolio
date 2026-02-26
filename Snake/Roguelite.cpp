#include "Classes.h"

void Roguelite::gameLoop() {
	window.setFramerateLimit(60);

	while (window.isOpen()) {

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
		}

		hasHitSelf();

		//Render the next gameplay frame if the game hasn't ended
		if (!haveLost) {
			renderNextFrame();
			continue;
		}

		if (lossRoutine(HS_Roguelite)) {
			break;
		}
	}

	saveScore(HS_Roguelite);
}