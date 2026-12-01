#pragma once
#include <SFML/Graphics.hpp>
#include "GameObject.h"

using namespace sf;

class Player : public GameObject
{
protected:

	/*************** Clo animation variables ***************/
	// And a texture
	Texture m_Texture;

	sf::Vector2i sheetCoordinate; // Coordinate on spritesheet
	sf::Vector2i spriteSize;

	int animation_it_limit;
	bool horizontal{ true };
	int ani_counter{};
	int counter{};
	Clock clock;
	float timeElapsed;
	float animationTimer = 0;
	/*************** Clo animation variables end ***************/


	// How long does a jump last
	float m_JumpDuration;

	// Is character currently jumping or falling
	bool m_IsJumping = false;
	bool m_IsFalling = true;

	// Which directions is the character currently walking in
	bool m_WalkLeftPressed = false;
	bool m_WalkRightPressed = false;

	// Which directions is the character currently running in
	bool m_RunLeftPressed = false;
	bool m_RunRightPressed = false;

	// How long has this jump lasted so far
	float m_TimeThisJump;

	// Has the player just initialted a jump
	bool m_JustJumped = false;

	// Private variables and functions come next
private:
	// What is the gravity
	float m_Gravity;

	// How fast is the character
	float m_MaxWalkSpeed = 300;
	float m_MaxRunSpeed = 700;
	float m_VelocityX = 0;
	float m_Acceleration = 0.9;
	float m_Deceleration = 4;

	const int START_POWER = 0;
	const int START_FULL_POWER = 100;
	int m_FullPower = START_FULL_POWER;
	int m_Power = START_POWER;

	const int START_HEALTH = 100;
	int m_FullHealth = START_HEALTH;
	int m_Health = START_HEALTH;

	// When was the gameactor last hit
	Time m_timeLastHit;


	// Where are the characters various body parts?
	FloatRect m_Feet;
	FloatRect m_Head;
	FloatRect m_Right;
	FloatRect m_Left;

	// source of info about keys being stored in a Key enum in the Keyboard class - https://www.sfml-dev.org/documentation/2.6.1/classsf_1_1Keyboard.html. 
	// the enum variables to store the default action key bindings
	Keyboard::Key m_DefaultJumpButton = Keyboard::Space;
	Keyboard::Key m_DefaultMoveLeftButton = Keyboard::A;
	Keyboard::Key m_DefaultMoveRightButton = Keyboard::D;
	Keyboard::Key m_DefaultRunButton = Keyboard::LShift;

	// the enum variables to store action key bindings
	Keyboard::Key m_JumpButton = m_DefaultJumpButton;
	Keyboard::Key m_MoveLeftButton = m_DefaultMoveLeftButton;
	Keyboard::Key m_MoveRightButton = m_DefaultMoveRightButton;
	Keyboard::Key m_RunButton = m_DefaultRunButton;

	// And a texture
	//Texture m_Texture;

	// All our public functions will come next
public:
	// A constructor specific to Player
	Player(); // our version didn't have this here

	void spawn(Vector2f startPosition, float gravity);

	// The overriden input handler for Player
	bool handleInput();

	//setSprite to use correct animation cell
	void setSpriteFromSheet(sf::IntRect textureBox); // clo

	enum class Direction { LEFT, RIGHT };
	Direction facingDirection = Direction::RIGHT;

	//move the rectangle to the next cell in the animation
	void moveTextureRect(); // clo

	int getPower() const;
	void setPower(int health);
	int getFullPower() const;
	void setFullPower(int power);
	int getStartPower() const;
	int getStartFullPower() const;

	int getHealth() const;
	void setHealth(int health);
	int getFullHealth() const;
	void setFullHealth(int fullHealth);
	int getStartHealth() const;

	// Handle the player getting hit by an enemy
	bool hit(Time hitTime, int damage);

	// enable gravity when player not jumping
	void startFalling();

	// player falling inside enemy
	bool isFalling() const;


	// A rectangle representing the position of different parts of the sprite
	FloatRect getFeet();
	FloatRect getHead();
	FloatRect getRight();
	FloatRect getLeft();

	Sprite getSpriteFromSheet(); // clo

	void setJumpButton(Keyboard::Key key);
	void setMoveLeftButton(Keyboard::Key key);
	void setMoveRightButton(Keyboard::Key key);
	void setRunButton(Keyboard::Key key);

	Keyboard::Key getJumpButton();
	Keyboard::Key getMoveLeftButton();
	Keyboard::Key getMoveRightButton();
	Keyboard::Key getRunButton();

	void restoreDefaultButtons();

	// Make the character walk
	void walkLeft(float elapsedTime);
	void walkRight(float elapsedTime);

	// Make the character run
	void runLeft(float elapsedTime);
	void runRight(float elapsedTime);

	// Make the character slide to a stop
	void slideStopRight(float elapsedTime);
	void slideStopLeft(float elapsedTime);

	// Make the character stand firm
	void stopFalling(float position);
	void stopRight(float position);
	void stopLeft(float position);
	void stopJump();

	// Where is the center of the character
	Vector2f getCenter();

	// We will call this function once every frame
	void update(float elapsedTime);

};
