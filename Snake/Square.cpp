#include <time.h>	//Random numbers
#include "Classes.h"

Square::Square() {
	pos = sf::Vector2f(0, 0);
	size = 25.f;
	color = sf::Color(255, 255, 255);

	rect = sf::RectangleShape(sf::Vector2f(size, size));
	rect.setFillColor(color);
	rect.setOutlineThickness(-1);
	rect.setOutlineColor(sf::Color(255, 255, 255));

	rect.setPosition(pos);

	currDirection = none;

	totalObjects += 1;
	currObject = totalObjects;

	//Values come from screen resolution (1920x1080) minus the play area (725x725) divided by 2
	leftBound = 422.5;
	rightBound = leftBound + 1075;
	upperBound = 2.5;
	lowerBound = 1077.5;
}

Square::Square(sf::Color color, bool hasOutline) {
	pos = sf::Vector2f(0, 0);
	size = 25.f;
	this->color;

	rect = sf::RectangleShape(sf::Vector2f(25.f, 25.f));
	rect.setFillColor(color);

	if (hasOutline) {
		rect.setOutlineThickness(-1);
		rect.setOutlineColor(sf::Color(255, 255, 255));
	}

	rect.setPosition(pos);

	currDirection = none;

	totalObjects += 1;
	currObject = totalObjects;

	//Values come from screen resolution (1920x1080) minus the play area (725x725) divided by 2
	leftBound = 422.5;
	rightBound = leftBound + 1075;
	upperBound = 2.5;
	lowerBound = 1077.5;
}

Square::~Square() {
	std::cout << "Square object " + std::to_string(currObject) + " destroyed!" << std::endl;
}

sf::RectangleShape& Square::getRect()  {
	return rect;
}

sf::Vector2f Square::getPos() const {
	return pos;
}

void Square::setPos(float x, float y) {
	pos = sf::Vector2f(x, y);
	rect.setPosition(pos);
}

void Square::setPos(sf::Vector2f newPos) {
	pos = newPos;
	rect.setPosition(pos);
}

//Randomly set the position of the Square object
void Square::setRandomPos() {
	//Highest digit that can be multiplied by 25 (square size) and equate to 1075 (Game size) or less
	const int maxRandVal = 43;

	pos = sf::Vector2f(((rand() % maxRandVal) * 25 + leftBound), ((rand() % maxRandVal) * 25) + upperBound);
	rect.setPosition(pos);
}

void Square::setPosDiff(float x, float y) {
	posDiff.x = x;
	posDiff.y = y;
}

sf::Vector2f Square::getPosDiff() const {
	return posDiff;
}

void Square::setColor(sf::Color newColor) {
	color = newColor;
	rect.setFillColor(color);
}

void Square::setTotalObjects(int t) {
	totalObjects = t;
}

bool Square::isInBounds() const {
	if (pos.x < leftBound) {
		return 0;
	}
	else if (pos.y < upperBound) {
		return 0;
	}
	else if (pos.x > rightBound - size) {
		return 0;
	}
	else if (pos.y > lowerBound - size) {
		return 0;
	}
	return 1;
}