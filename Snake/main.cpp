#include <SFML/Graphics.hpp>
#include <time.h>				//Random numbers
#include <iostream>				//Debugging
#include <vector>
#include <fstream>
#include <string>
#include "Classes.h"

//Initialize static data member to track object creation for debugging
int Square::totalObjects = 0;

int main() {
	srand(time(NULL));
	sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
	sf::RenderWindow window(desktop, "Snake", sf::Style::Fullscreen);
	sf::Event event;
	Square objQuantityContainer;	//Exists solely to reset Square's static variable due to scope reasons

	//Button creation and placement
	int centerX = window.getSize().x / 2;
	int centerY = window.getSize().y / 2;
	Button B_Classic(sf::Vector2f(centerX, centerY - 80), sf::Vector2f(175, 60), "Classic");
	Button B_Escalation(sf::Vector2f(centerX, centerY), sf::Vector2f(250, 60), "Escalation");
	Button B_Roguelite(sf::Vector2f(centerX, centerY + 80), sf::Vector2f(235, 60), "Roguelite");
	B_Roguelite.offsetText(0, 5);

	//Text and font creation
	sf::Font font;
	if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
		std::cout << "Font failed to load" << std::endl;
	}
	sf::Text cornerText("v1.2 | Esc to close", font, 24);
	cornerText.move(sf::Vector2f(5, 0));

	window.setFramerateLimit(60);

	//Main menu and container for the game
	while (window.isOpen()) {

		while (window.pollEvent(event)) {
			switch (event.type) {
				case sf::Event::Closed:
					window.close();
					break;
				case sf::Event::KeyPressed:
					if (event.key.code == sf::Keyboard::Escape) {
						window.close();
					}
					break;
				default:
					break;
			}
		}

		//Check how the mouse is interacting with each button
		B_Classic.update(event, window);
		B_Escalation.update(event, window);
		B_Roguelite.update(event, window);

		window.clear(sf::Color(0, 8, 20));

		window.draw(B_Classic.getButton());
		window.draw(B_Classic.getText());
		window.draw(B_Escalation.getButton());
		window.draw(B_Escalation.getText());
		window.draw(B_Roguelite.getButton());
		window.draw(B_Roguelite.getText());
		window.draw(cornerText);

		window.display();

		//Check which button is pressed, if any, and run the corresponding game mode
		if (B_Classic.buttonState == Button::clicked) {
			Classic GM_Classic(window, font, cornerText);
			GM_Classic.gameLoop();
		}
		else if (B_Escalation.buttonState == Button::clicked) {
			Escalation GM_Escalation(window, font, cornerText);
			GM_Escalation.gameLoop();
		}
		else if (B_Roguelite.buttonState == Button::clicked) {
			Roguelite GM_Roguelite(window, font, cornerText);
			GM_Roguelite.gameLoop();
		}

		//Resets static object tracker variable inside Square class
		objQuantityContainer.setTotalObjects(0);
	}

	return 0;
}