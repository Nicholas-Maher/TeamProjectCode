#include "Engine.h"

bool Engine::detectCollisions(Player& character)
{
	bool reachedGoal = false;

	// enebale gravity
	character.startFalling();

	// Make a rect for all his parts
	FloatRect detectionZone = character.getPosition();

	// Make a FloatRect to test each block
	FloatRect block;

	block.width = TILE_SIZE;
	block.height = TILE_SIZE;

	// Build a zone around thomas to detect collisions
	int startX = (int)(detectionZone.left / TILE_SIZE) - 1;
	int startY = (int)(detectionZone.top / TILE_SIZE) - 1;
	int endX = (int)(detectionZone.left / TILE_SIZE) + 2;

	// Thomas is quite tall so check a few tiles vertically
	int endY = (int)(detectionZone.top / TILE_SIZE) + 3;

	// Make sure we don't test positions lower than zero
	// Or higher than the end of the array
	if (startX < 0)startX = 0;
	if (startY < 0)startY = 0;
	if (endX >= m_LM.getLevelSize().x)
		endX = m_LM.getLevelSize().x;
	if (endY >= m_LM.getLevelSize().y)
		endY = m_LM.getLevelSize().y;

	bool playerDamaged = false;

	// Has the character fallen out of the map?
	// This can be part of level manager
	FloatRect level(0, 0, m_LM.getLevelSize().x * TILE_SIZE, m_LM.getLevelSize().y * TILE_SIZE);
	if (!character.getPosition().intersects(level))
	{
		// respawn the character changeing this mean he falls for every with out end
		character.spawn(m_LM.getStartPosition(), GRAVITY);
		character.hit(m_GameTimeTotal, 20); // the player loses 20 health when they fall off the map
		// sends the player to the game over screen if they run out of health
		if (character.getHealth() <= 0)
		{
			m_GameOverScreen.setMainText("You died!");
			m_LevelTimeElapsed = 0; // resets the level timer
			state = State::GAME_OVER;
		}
	}

	/********************* pickup collision detection *************************************/
	for (m_vpPickupsIter = m_vpPickups.begin(); m_vpPickupsIter != m_vpPickups.end(); ++m_vpPickupsIter)
	{
		// power orbs
		if ((*m_vpPickupsIter)->getType() == "PowerOrb")
		if (m_Player.getPosition().intersects((*m_vpPickupsIter)->getPosition()) && (*m_vpPickupsIter)->isActive())
		{
			if (m_Player.getPower() < m_Player.getFullPower())
			{
				(*m_vpPickupsIter)->gotIt();
				m_Player.setPower(m_Player.getPower() + (*m_vpPickupsIter)->getValue()); // increases the player's power level by the orb value
			}
		}
	}

	/*Nicholas -- player Bourder*/

// Nicholas - I found that the player has a feet collision box.
// I use it to check if the player touches the top of an enemy.
// If they collide, the enemy is set to not alive.

	// Nicholas - Check if player touches enemy's head
	for (Enemy* enemy : m_vpEnemies)// vecotor of pointers of type enemies
	{
		// Only alive enemies
		if (enemy->getIsAlive())
		{
			// get enemies actual sprite bounds
			FloatRect enemyBounds = enemy->getBounds();

			// player bounds
			FloatRect playerBounds = character.getPosition();

			//horizontal overlap
			bool horizontalOverlap = playerBounds.left < enemyBounds.left + enemyBounds.width && playerBounds.left + playerBounds.width > enemyBounds.left;

			// check player is on top of enemy
			float playerBottom = playerBounds.top + playerBounds.height;

			bool touchingEnemyHead = horizontalOverlap && playerBounds.top < enemyBounds.top && playerBottom >= enemyBounds.top && playerBottom <= enemyBounds.top + 12.f;

			if (touchingEnemyHead)
			{
				// damage counts when player falling
				if (character.isFalling())
				{
					// damage registered only once per jump
					if (!enemy->getStompRegistered())
					{
						// reduce enemy health
						enemy->takeStompDamage();
						// registered stomp
						enemy->setStompRegistered(true);
					}

					// stop player geting inside enemy
					// only land if enemy alive
					if (enemy->getIsAlive())
					{
						character.stopFalling(enemyBounds.top);
					}
					
				}

			}
			else
			{
				//allow another jump when player leaves enemy only
				enemy->setStompRegistered(false);

				// Player touch side of the enemy
				if (character.getPosition().intersects(enemyBounds))
				{
					// stop player walk trough enemy
					if (character.getRight().intersects(enemyBounds))
					{
						character.stopRight(enemyBounds.left);
					}
					else if (character.getLeft().intersects(enemyBounds))
					{
						character.stopLeft(enemyBounds.left + enemyBounds.width);
					}

					// player reduced 10 damage after cool down
					if (character.hit(m_GameTimeTotal, 10))
					{
						// player has no health
						if (character.getHealth() <= 0)
						{
							// display time
							string finalTime = convertTimeToString(m_LevelTimeElapsed);
							// Player dies
							m_GameOverScreen.setMainText("\nJourney last: " + finalTime + "\n");
							// reset clock after death
							m_LevelTimeElapsed = 0;
							// game over screen
							state = State::GAME_OVER;
						}

					}
				}
			}

		}

	}
	// End of Code for  eney to be destroyed when on hit of head.

	// Get the player's current position.
	FloatRect playerBounds = character.getPosition();

	float levelWidth =
		m_LM.getLevelSize().x * TILE_SIZE;

	// Stop the player at the left edge.
	if (playerBounds.left < 0.f)
	{
		character.stopLeft(0.0f);
	}

	// Update the player's position after the correction.
	playerBounds = character.getPosition();

	// Stop the player at the right edge.
	if (playerBounds.left + playerBounds.width > levelWidth)
	{
		character.stopRight(levelWidth);
	}

	/*End of Nicholas - code*/

	for (int x = startX; x < endX; x++)
	{
		for (int y = startY; y < endY; y++)
		{
			// Initialize the starting position of the current block
			block.left = x * TILE_SIZE;
			block.top = y * TILE_SIZE;

			// Has character been burnt or drowned?
			// Use head as this allows him to sink a bit
			if (m_ArrayLevel[y][x] == 2 || m_ArrayLevel[y][x] == 3)
			{
				if (character.getHead().intersects(block))
				{
					character.spawn(m_LM.getStartPosition(), GRAVITY);
					// Which sound should be played?
					if (m_ArrayLevel[y][x] == 2)// Fire, ouch!
					{
						// Play a sound
						m_SM.playFallInFire();
						character.spawn(m_LM.getStartPosition(), GRAVITY);
						character.hit(m_GameTimeTotal, 20); // the player loses 20 health when they fall into fire
						// sends the player to the game over screen if they run out of health
						if (character.getHealth() <= 0)
						{
							m_GameOverScreen.setMainText("You died!");
							m_LevelTimeElapsed = 0; // resets the level timer
							state = State::GAME_OVER;
						}

					}
					else // Water
					{
						// Play a sound
						m_SM.playFallInWater();
						character.spawn(m_LM.getStartPosition(), GRAVITY);
						character.hit(m_GameTimeTotal, 20); // the player loses 20 health when they fall into water
						// sends the player to the game over screen if they run out of health
						if (character.getHealth() <= 0)
						{
							m_GameOverScreen.setMainText("You died!");
							m_LevelTimeElapsed = 0; // resets the level timer
							state = State::GAME_OVER;
						}
					}
				}
			}


			// Is character colliding with a regular block
			if (m_ArrayLevel[y][x] == 1 || m_ArrayLevel[y][x] == 5)
			{

				if (character.getRight().intersects(block))
				{
					character.stopRight(block.left);
				}
				else if (character.getLeft().intersects(block))
				{
					character.stopLeft(block.left);
				}


				if (character.getFeet().intersects(block))
				{
					character.stopFalling(block.top);
				}
				else if (character.getHead().intersects(block))
				{
					character.stopJump();
				}
			}

			// More collision detection here once we have learned about particle effects
			// Has the characters' feet touched fire or water?
			// If so, start a particle effect
			// Make sure this is the first time we have detected this
			// by seeing if an effect is already running
			if (!m_PS.running()) {
				if (m_ArrayLevel[y][x] == 2 || m_ArrayLevel[y][x] == 3)
				{
					if (character.getFeet().intersects(block))
					{
						// position and start the particle system
						m_PS.emitParticles(character.getCenter());

					}
				}
			}

			// Has the character reached the goal?
			if (m_ArrayLevel[y][x] == 4)
			{
				// Character has reached the goal
				reachedGoal = true;
			}
		}
	}

	// All done, return, whether or not a new level might be required
	return reachedGoal;
}