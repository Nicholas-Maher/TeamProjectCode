#include "Player.h"
#include "LevelManager.h"
#include "TextureHolder.h"
#include <iostream>

Player::Player()
{
	// Associate a texture with the sprite
	m_Sprite = Sprite(TextureHolder::GetTexture("graphics/spritesheetnobored-810-730.png"));
	m_Sprite.setTextureRect(sf::IntRect{261, 0, 65, 100 });
	ani_counter = 1;

	m_JumpDuration = .45;
	m_Health = m_FullHealth;
	m_Power = START_POWER;
}

void Player::spawn(Vector2f startPosition, float gravity)
{
	// Place the Player at the starting point
	m_Position.x = startPosition.x;
	m_Position.y = startPosition.y;

	// Initialize the gravity
	m_Gravity = gravity;


	// reset jumping and falling states
	m_IsJumping = false;
	m_IsFalling = true;
	m_TimeThisJump = 0;

	// Move the sprite in to position
	m_Sprite.setPosition(m_Position);

	m_WalkLeftPressed = false;
	m_WalkRightPressed = false;
	m_RunLeftPressed = false;
	m_RunRightPressed = false;
}

void Player::update(float elapsedTime)
{
	// if the player is idle, their sprite is set to be the idle sprite
	if (!m_WalkLeftPressed && !m_WalkRightPressed && !m_RunLeftPressed && !m_RunRightPressed && !m_IsFalling)
	{
		m_Sprite.setTextureRect(sf::IntRect{ 261, 0, 65, 100 });
		/*
		if (facingDirection == Direction::RIGHT)
		{
			
			// how to flip a sprite - https://gamedev.stackexchange.com/questions/169759/how-can-i-flip-a-sprite-in-sfml
			m_Sprite.setScale(1.f, 1.f);
			m_Sprite.setOrigin(0.f, 0.f);
		}
		else
		{
			m_Sprite.setScale(-1.f, 1.f);
			m_Sprite.setOrigin(65.f, 0.f);
		}
		*/
		
	}
	else
	{
		m_Sprite.setOrigin(0.f, 0.f);
	}

	timeElapsed = elapsedTime; // needed for cycling between animations

	/********    walking        ********/
	if (m_WalkRightPressed)
	{
		walkRight(elapsedTime);
	}

	if (m_WalkLeftPressed)
	{
		walkLeft(elapsedTime);
	}

	/************   running      *************/
	// incrementally increases speed while right is pressed until max speed is reached
	if (m_RunRightPressed)
	{
		runRight(elapsedTime);
	}

	// incrementally increases speed while left is pressed until max speed is reached
	if (m_RunLeftPressed)
	{
		runLeft(elapsedTime);
	}

	// If there is no input for walking or running in any direction, the Player will slide quickly to a stop in the direction they were last travelling
	if (!m_WalkRightPressed && !m_WalkLeftPressed && !m_RunRightPressed && !m_RunLeftPressed)
	{
		if (m_VelocityX > 0)
		{
			slideStopRight(elapsedTime);
		}
		else if (m_VelocityX < 0)
		{
			slideStopLeft(elapsedTime);
		}
	}

	// Handle Jumping
	if (m_IsJumping)
	{
		// Update how long the jump has been going
		m_TimeThisJump += elapsedTime;

		//3rd row of sprite sheet 4 characters
		setSpriteFromSheet(sf::IntRect(261, 100, 261, 100));
		//move the rectangle to the appropriate cell
		moveTextureRect();

		// Is the jump going upwards
		if (m_TimeThisJump < m_JumpDuration)
		{
			// Move up at twice gravity
			m_Position.y -= m_Gravity * 2 * elapsedTime;
		}
		else
		{
			m_IsJumping = false;
			m_IsFalling = true;
		}
	}

	// Apply gravity
	if (m_IsFalling)
	{
		m_Position.y += m_Gravity * elapsedTime;
	}

	// Update the rect for all body parts
	FloatRect r = getPosition();


	// Feet
	m_Feet.left = r.left + 3;
	m_Feet.top = r.top + r.height - 1;
	m_Feet.width = r.width - 6;
	m_Feet.height = 1;

	// Head
	m_Head.left = r.left;
	m_Head.top = r.top + (r.height * .3);
	m_Head.width = r.width;
	m_Head.height = 1;

	// Right
	m_Right.left = r.left + r.width - 2;
	m_Right.top = r.top + r.height * .35;
	m_Right.width = 1;
	m_Right.height = r.height * .3;

	// Left
	m_Left.left = r.left;
	m_Left.top = r.top + r.height * .5;
	m_Left.width = 1;
	m_Left.height = r.height * .3;

	// Move the sprite into position
	m_Sprite.setPosition(m_Position);

}
// player gravity when not jumping
void Player::startFalling()
{
	if (!m_IsJumping)
	{
		m_IsFalling = true;
	}
}

// player falling inside enemy
bool Player::isFalling() const
{
	return m_IsFalling;
}

int Player::getHealth() const
{
	return m_Health;
}

void Player::setHealth(int health)
{
	m_Health = health;
}

int Player::getFullHealth() const
{
	return m_FullHealth;
}

void Player::setFullHealth(int fullHealth)
{
	m_FullHealth = fullHealth;
}

int Player::getStartHealth() const
{
	return START_HEALTH;
}

int Player::getPower() const
{
	return m_Power;
}

void Player::setPower(int power)
{
	m_Power = power;
}

int Player::getFullPower() const
{
	return m_FullPower;
}

void Player::setFullPower(int fullPower)
{
	m_FullPower = fullPower;
}

int Player::getStartPower() const
{
	return START_POWER;
}

int Player::getStartFullPower() const
{
	return START_FULL_POWER;
}

Vector2f Player::getCenter()
{
	return Vector2f(
		m_Position.x + m_Sprite.getGlobalBounds().width / 2,
		m_Position.y + m_Sprite.getGlobalBounds().height / 2
	);
}

FloatRect Player::getFeet()
{
	return m_Feet;
}

FloatRect Player::getHead()
{
	return m_Head;
}

FloatRect Player::getLeft()
{
	return m_Left;
}

FloatRect Player::getRight()
{
	return m_Right;
}

bool Player::hit(Time hitTime, int damage)
{
	if (hitTime.asMilliseconds() - m_timeLastHit.asMilliseconds() > 300)// 3 tenths of second
	{
		m_timeLastHit = hitTime;
		m_Health -= damage;
		//std::cout << "hit time: " << hitTime.asSeconds() << std::endl;
		return true;
	}
	else
	{
		return false;
	}
}

/****** Player movement methods - Patrick *****/
void Player::walkRight(float elapsedTime)
{
	facingDirection = Direction::RIGHT;
	// prevents the long slide issue while when changing direction while moving
	if (m_VelocityX < 0)
	{
		m_VelocityX += m_MaxWalkSpeed * m_Deceleration * elapsedTime;
	}
	else
	{
		m_VelocityX += m_MaxWalkSpeed * m_Acceleration * elapsedTime;
	}

	// Stop accelerating once top speed is reached
	if (m_VelocityX > m_MaxWalkSpeed)
	{
		m_VelocityX = m_MaxWalkSpeed;
	}
	// Multiplying by delta t is needed here to prevent the character hitting max speed immediately
	m_Position.x += m_VelocityX * elapsedTime;

	//2nd row of sprite sheet 4 characters
	setSpriteFromSheet(sf::IntRect(0, 0, 261, 100));
	//move the rectangle to the appropriate cell
	moveTextureRect();
}

void Player::walkLeft(float elapsedTime)
{
	facingDirection = Direction::LEFT;

	if (m_VelocityX > 0)
	{
		m_VelocityX -= m_MaxWalkSpeed * m_Deceleration * elapsedTime;
	}
	else
	{
		m_VelocityX -= m_MaxWalkSpeed * m_Acceleration * elapsedTime;
	}

	if (m_VelocityX < -m_MaxWalkSpeed)
	{
		m_VelocityX = -m_MaxWalkSpeed;
	}
	m_Position.x += m_VelocityX * elapsedTime;

	//1st row of sprite sheet 4 characters
	setSpriteFromSheet(sf::IntRect(0, 100, 261, 100));
	//move the rectangle to the appropriate cell
	moveTextureRect();
}

void Player::runRight(float elapsedTime)
{
	facingDirection = Direction::RIGHT;
	if (m_VelocityX < 0)
	{
		m_VelocityX += m_MaxRunSpeed * m_Deceleration * elapsedTime;
	}
	else
	{
		m_VelocityX += m_MaxRunSpeed * m_Acceleration * elapsedTime;
	}

	// Stop accelerating once top speed is reached
	if (m_VelocityX > m_MaxRunSpeed)
	{
		m_VelocityX = m_MaxRunSpeed;
	}
	// Multiplying by delta t is needed here to prevent the character hitting max speed immediately
	m_Position.x += m_VelocityX * elapsedTime;

	//2nd row of sprite sheet 4 chara2ters
	setSpriteFromSheet(sf::IntRect(0, 226, 261, 100));
	//move the rectangle to the appropriate cell
	moveTextureRect();
}

void Player::runLeft(float elapsedTime)
{
	facingDirection = Direction::LEFT;
	if (m_VelocityX > 0)
	{
		m_VelocityX -= m_MaxRunSpeed * m_Deceleration * elapsedTime;
	}
	else
	{
		m_VelocityX -= m_MaxRunSpeed * m_Acceleration * elapsedTime;
	}

	if (m_VelocityX < -m_MaxRunSpeed)
	{
		m_VelocityX = -m_MaxRunSpeed;
	}
	m_Position.x += m_VelocityX * elapsedTime;

	//1st row of sprite sheet 4 characters
	setSpriteFromSheet(sf::IntRect(0, 326, 261, 100));
	//move the rectangle to the appropriate cell
	moveTextureRect();
}

void Player::slideStopRight(float elapsedTime)
{
	m_VelocityX -= m_MaxWalkSpeed * m_Deceleration * elapsedTime;

	if (m_VelocityX < 0)
	{
		m_VelocityX = 0;
	}
	m_Position.x += m_VelocityX * elapsedTime;
}

void Player::slideStopLeft(float elapsedTime)
{
	m_VelocityX += m_MaxWalkSpeed * m_Deceleration * elapsedTime;

	if (m_VelocityX > 0)
	{
		m_VelocityX = 0;
	}
	m_Position.x += m_VelocityX * elapsedTime;
}
/****** End Player movement methods - Patrick *****/

void Player::stopFalling(float position)
{
	m_Position.y = position - getPosition().height;
	m_Sprite.setPosition(m_Position);

	m_IsJumping = false;
	m_IsFalling = false;
}

void Player::stopRight(float position)
{

	m_Position.x = position - m_Sprite.getGlobalBounds().width;
	m_Sprite.setPosition(m_Position);
}

void Player::stopLeft(float position)
{
	m_Position.x = position + m_Sprite.getGlobalBounds().width;
	m_Sprite.setPosition(m_Position);
}

void Player::stopJump()
{
	// Stop a jump early 
	m_IsJumping = false;
	m_IsFalling = true;
}

void Player::setSpriteFromSheet(sf::IntRect textureBox)
{
	int sptieWidth = 65; // the Width of all the player sptites
	int sptieHeight = 100; // the Height of all the player sptites
	sheetCoordinate = sf::Vector2i(textureBox.left, textureBox.top);
	spriteSize = sf::Vector2i(sptieWidth, sptieHeight);
	if (textureBox.width > sptieWidth)
	{
		animation_it_limit = textureBox.width / sptieWidth;

		horizontal = true;
	}
	else if (textureBox.height > sptieHeight)
	{
		animation_it_limit = textureBox.height / sptieHeight;
		horizontal = false;
	}
	else
		throw std::logic_error("Animation bounding box must contain multiply sprites, setSprite(sf::IntRect )\n");
	m_Sprite.setTextureRect(sf::IntRect{ sheetCoordinate, spriteSize });

}

void Player::moveTextureRect()
{
	// if the animation counter is greater than the animation limit reset to 1;
	if (ani_counter == animation_it_limit)
	{
		ani_counter = 0;
	}

	if (horizontal)
	{
		m_Sprite.setTextureRect(sf::IntRect(sheetCoordinate + sf::Vector2i(spriteSize.x * ani_counter, 0), spriteSize));
	}
	else
	{
		m_Sprite.setTextureRect(sf::IntRect(sheetCoordinate + sf::Vector2i(0, spriteSize.y * ani_counter), spriteSize));
	}

	//increment animation counter to point to the next frame
	double timePerFrame;
	timePerFrame = 1.0 / 6.0;
	animationTimer = animationTimer + timeElapsed;
	if (animationTimer > timePerFrame)
	{
		ani_counter++;
		animationTimer = 0;
	}
}

Sprite Player::getSpriteFromSheet()
{
	return m_Sprite;
}

/****************     Key binding setting functions     ********************/
void Player::setJumpButton(Keyboard::Key key)
{
	m_JumpButton = key;
}
void Player::setMoveLeftButton(Keyboard::Key key)
{
	m_MoveLeftButton = key;
}
void Player::setMoveRightButton(Keyboard::Key key)
{
	m_MoveRightButton = key;
}
void Player::setRunButton(Keyboard::Key key)
{
	m_RunButton = key;
}

Keyboard::Key Player::getJumpButton()
{
	return m_JumpButton;
}

Keyboard::Key Player::getMoveLeftButton()
{
	return m_MoveLeftButton;
}

Keyboard::Key Player::getMoveRightButton()
{
	return m_MoveRightButton;
}

Keyboard::Key Player::getRunButton()
{
	return m_RunButton;
}

void Player::restoreDefaultButtons()
{
	m_JumpButton = m_DefaultJumpButton;
	m_MoveLeftButton = m_DefaultMoveLeftButton;
	m_MoveRightButton = m_DefaultMoveRightButton;
	m_RunButton = m_DefaultRunButton;
}
/****************    End of Key binding setting functions     ********************/

// A virtual function
bool Player::handleInput()
{
	m_JustJumped = false;

	Keyboard::Key jumpButton = Keyboard::W;
	//Keyboard::

	if (Keyboard::isKeyPressed(m_JumpButton))
	{
		// Start a jump if not already jumping
		// but only if standing on a block (not falling)
		if (!m_IsJumping && !m_IsFalling)
		{
			m_IsJumping = true;
			m_TimeThisJump = 0;
			m_JustJumped = true;
		}
	}
	else
	{
		if (m_IsJumping)
		{
			m_IsJumping = false;
			m_IsFalling = true;
		}


	}

	// Check if walking keys are pressed
	if (Keyboard::isKeyPressed(m_MoveLeftButton))
	{
		m_WalkLeftPressed = true;
	}
	else
	{
		m_WalkLeftPressed = false;
	}

	if (Keyboard::isKeyPressed(m_MoveRightButton))
	{
		m_WalkRightPressed = true;
	}
	else
	{
		m_WalkRightPressed = false;
	}

	// Check if running keys are pressed
	if (Keyboard::isKeyPressed(m_MoveLeftButton) && Keyboard::isKeyPressed(m_RunButton))
	{
		m_WalkLeftPressed = false;
		m_RunLeftPressed = true;
	}
	else
	{
		m_RunLeftPressed = false;
	}

	if (Keyboard::isKeyPressed(m_MoveRightButton) && Keyboard::isKeyPressed(m_RunButton))
	{
		m_WalkRightPressed = false;
		m_RunRightPressed = true;
	}
	else
	{
		m_RunRightPressed = false;
	}


	return m_JustJumped;
}