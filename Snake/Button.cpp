#include "Classes.h"

//Custom position, size, and text
Button::Button(sf::Vector2f buttonPos, sf::Vector2f buttonSize, std::string text) {
	this->buttonPos;
	buttonState = normal;

	//Color setup
	bgNormal = sf::Color(80, 220, 255);
	bgHover = sf::Color(80, 220, 255);
	bgPressed = sf::Color(55, 155, 180);
	textNormal = sf::Color(0, 0, 0);
	textHover = sf::Color(0, 0, 0);
	textPressed = sf::Color(0, 0, 0);
	borderNormal = sf::Color(255, 255, 255, 0);
	borderHover = sf::Color(255, 255, 255, 255);
	borderPressed = sf::Color(255, 255, 255, 255);

	//Text setup
	fontSize = 50;
	buttonText.setString(text);
	if (!buttonFont.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
		std::cout << "Font failed to load." << std::endl;
	}
	buttonText.setFont(buttonFont);
	buttonText.setCharacterSize(fontSize);
	buttonText.setFillColor(textNormal);

	//Defaults
	borderThickness = 5.f;
	this->buttonSize;
	button = sf::RectangleShape(buttonSize);
	button.setFillColor(bgNormal);
	button.setOutlineThickness(borderThickness);
	button.setOutlineColor(borderNormal);

	//Position
	sf::FloatRect buttonLocal = button.getLocalBounds();
	button.setOrigin(buttonLocal.left + buttonLocal.width / 2.f, buttonLocal.top + buttonLocal.height / 2.f);
	button.setPosition(buttonPos);

	sf::FloatRect textLocal = buttonText.getLocalBounds();
	buttonText.setOrigin(textLocal.left + textLocal.width / 2.f, textLocal.top + textLocal.height / 2.f);
	buttonText.setPosition(buttonPos.x, buttonPos.y);

	clickLock = 0;
}

sf::RectangleShape& Button::getButton() {
	return button;
}

sf::Text& Button::getText() {
	return buttonText;
}

void Button::offsetText(float x, float y) {
	buttonText.move(x, y);
}

//Checks if the cursor is hovering over, pressing, or outside the button
void Button::update(sf::Event& event, sf::RenderWindow& window) {
	sf::Vector2i mousePos = sf::Mouse::getPosition(window);

	//True if the cursor is inside the button
	bool isMouseInButton = mousePos.x >= button.getPosition().x - button.getGlobalBounds().width / 2
		&& mousePos.x <= button.getPosition().x + button.getGlobalBounds().width / 2
		&& mousePos.y >= button.getPosition().y - button.getGlobalBounds().height / 2
		&& mousePos.y <= button.getPosition().y + button.getGlobalBounds().height / 2;

	//Checks if the cursor is over the button
	if (event.type == sf::Event::MouseMoved) {
		if (isMouseInButton) {
			buttonState = hovered;
		}
		else {
			buttonState = normal;
		}
	}

	//Checks if the mouse is left-clicking the cursor
	if (event.type == sf::Event::MouseButtonPressed) {
		//Used to check only if the button is pressed, held, etc.
		if (event.mouseButton.button == sf::Mouse::Left) {
			if (isMouseInButton) {
				buttonState = pressed;
			}
			else {
				buttonState = normal;
			}
		}

		//Used to check if the button is pressed for click detection
		if (event.mouseButton.button == sf::Mouse::Left && clickLock != 1) {
			if (isMouseInButton) {
				clickLock = 1;
			}
		}
	}

	//Checks if the left mouse button has been released
	if (event.type == sf::Event::MouseButtonReleased) {
		//Used to check only if the button is released
		if (event.mouseButton.button == sf::Mouse::Left) {
			if (isMouseInButton) {
				buttonState = hovered;
			}
			else {
				buttonState = normal;
			}
		}

		//Used to check if the button is released for click detection
		//Resets the click lock
		if (event.mouseButton.button == sf::Mouse::Left && clickLock == 1) {
			if (isMouseInButton) {
				clickLock = 0;
				buttonState = clicked;
			}
		}
	}

	//Update the state of the button depending on the above circumstances
	switch (buttonState) {
		case normal:
			button.setFillColor(bgNormal);
			buttonText.setFillColor(textNormal);
			button.setOutlineColor(borderNormal);
			break;
		case hovered:
			button.setFillColor(bgHover);
			buttonText.setFillColor(textHover);
			button.setOutlineColor(borderHover);
			break;
		case pressed:
			button.setFillColor(bgPressed);
			buttonText.setFillColor(textPressed);
			button.setOutlineColor(borderPressed);
			break;
	}
}