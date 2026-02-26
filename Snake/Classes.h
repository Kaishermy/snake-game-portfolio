#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <vector>
#include <iostream>

class Square {
public:
	enum Directions {
		none = 0,
		up = 1,
		left = 2,
		down = 3,
		right = 4
	} currDirection;

	Square();
	Square(sf::Color newColor, bool hasOutline);
	~Square();

	sf::RectangleShape& getRect();

	sf::Vector2f getPos() const;
	void setPos(float x, float y);
	void setPos(sf::Vector2f newPos);
	void setRandomPos();

	void setPosDiff(float x, float y);
	sf::Vector2f getPosDiff() const;

	void setColor(sf::Color newColor);

	void setTotalObjects(int t);

	bool isInBounds() const;

private:
	sf::Vector2f pos;
	sf::Vector2f posDiff;		//Difference in position between this square and the one in front of it
	sf::RectangleShape rect;
	sf::Color color;

	float size;
	static int totalObjects;	//Tracks how many Square objects have been created
	int currObject;				//The value of the current Square object
	float leftBound;
	float rightBound;
	float upperBound;
	float lowerBound;
};

class Button {
public:
	enum State {
		normal = 0,
		hovered = 1,
		pressed = 2,
		clicked = 3
	} buttonState;

	Button(sf::Vector2f pos, sf::Vector2f buttonSize, std::string text);

	sf::RectangleShape& getButton();
	sf::Text& getText();
	void offsetText(float x, float y);

	void update(sf::Event& event, sf::RenderWindow& window);

private:
	sf::Color bgNormal;
	sf::Color bgHover;
	sf::Color bgPressed;
	sf::Color textNormal;
	sf::Color textHover;
	sf::Color textPressed;
	sf::Color borderNormal;
	sf::Color borderHover;
	sf::Color borderPressed;

	float borderThickness;
	sf::Vector2f buttonSize;
	sf::Vector2f buttonPos;

	sf::RectangleShape button;
	sf::Font buttonFont;
	unsigned int fontSize;
	sf::Text buttonText;

	bool clickLock;
};

class Sounds {
public:
	Sounds();

	void playScoreSound();
	void playLoseSound();

private:
	sf::SoundBuffer scoreBuffer;
	sf::SoundBuffer loseBuffer;

	sf::Sound scoreSound;
	sf::Sound loseSound;
};

class GameMode {
public:
	GameMode(sf::RenderWindow& newWindow, sf::Font &newFont, sf::Text& newText);

	void readSaveFile();
	sf::Text centerText(sf::Text text, sf::RenderWindow& window);

	void fourthFrameLogic(int i);
	void moveSquares(bool isFourthFrame);
	void addSquare();

	void hasDirectionFlipped();
	void hasHitSelf();

	void renderNextFrame();

	bool lossRoutine(std::string highScore);
	void saveScore(std::string &highScore);

	virtual void gameLoop() = 0;

protected:
	std::string HS_Classic;
	std::string HS_Escalation;
	std::string HS_Roguelite;

	sf::RenderWindow& window;

	std::vector<Square*> squares;
	std::vector<Square*> cornerSquares;
	Sounds gameSounds;
	Square snakeHead;
	Square apple;
	Button B_Restart;

	sf::RectangleShape playBG;
	sf::Color newSquareColor;

	//Temporary phantom square to hold the previous direction that the head was facing
	//This square is not drawn onscreen, nor does it have intersection logic; it is pure storage
	//Unique pointer allows us to free the memory when we're done with the object (e.g. >2 squares)
	std::unique_ptr<Square> prevHeadDirection;

	sf::Font* font;
	sf::Text gameOverText;
	sf::Text scoreText;
	sf::Text* cornerText;

	int frameCounter;			//Stores the current frame number up to 4 to check every 4 frames
	int score;					//The score of the current game
	int numCorners;				//The number of corners in the snake in a specific frame.
								//This isn't declared inside a member function because
								//it should only reset on 4th frames.
	float velocity;				//The number of pixels that the snake will move each frame
	bool haveLost;				//If the snake head has collided with its body or the edge
	bool firstLoseFrameDone;	//If the first frame of the loss sequence has occurred

	sf::Event event;
};

class Classic : private GameMode {
public:
	Classic(sf::RenderWindow& newWindow, sf::Font & newFont, sf::Text& newText) :
		GameMode(newWindow, newFont, newText){}
	void gameLoop();
};

class Escalation : private GameMode {
public:
	Escalation(sf::RenderWindow& newWindow, sf::Font & newFont, sf::Text& newText) :
		GameMode(newWindow, newFont, newText) {}
	void gameLoop();
	void changeColor(int frameRate);
};

class Roguelite : private GameMode {
public:
	Roguelite(sf::RenderWindow& newWindow, sf::Font& newFont, sf::Text& newText) :
		GameMode(newWindow, newFont, newText) {}
	void gameLoop();
};