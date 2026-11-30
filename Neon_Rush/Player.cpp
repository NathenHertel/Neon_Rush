#include "Player.h"
#include "Assets.h"
#include "Shop.h"
#include "GamepadInput.h"
#include "Shake.h"

void Player::setHealth(int damage)
{
	health = health - damage;
}

void Player::UpdateAim(Vector2 mousePos, float dt)
{
	// ---------- CREATE / ROTATE TRIANGLE ----------
	Vector2 o1 = { 0.0f, -50.0f };
	Vector2 o2 = { -25.0f, 20.0f };
	Vector2 o3 = { 25.0f, 20.0f };

	Vector2 c = { (o1.x + o2.x + o3.x) / 3.0f,
				  (o1.y + o2.y + o3.y) / 3.0f };

	pivot = { _pos.x + c.x, _pos.y + c.y };

	// Turn toward the cursor with a little lag, taking the short way round.
	float target = atan2f(mousePos.y - pivot.y, mousePos.x - pivot.x);
	if (!aimInit) { aimAngle = target; aimInit = true; }

	float diff = target - aimAngle;
	while (diff > PI) diff -= 2.0f * PI;
	while (diff < -PI) diff += 2.0f * PI;
	aimAngle += diff * (1.0f - expf(-Balance::AIM_TURN_SPEED * dt));

	float rad = aimAngle + PI / 2.0f;

	auto rot = [&](Vector2 o)
		{
			float dx = o.x - c.x;
			float dy = o.y - c.y;

			return Vector2
			{
				pivot.x + dx * cosf(rad) - dy * sinf(rad),
				pivot.y + dx * sinf(rad) + dy * cosf(rad)
			};
		};

	v1 = rot(o1);
	v2 = rot(o2);
	v3 = rot(o3);
}

void Player::TakeDamage(float dmg)
{
	if (dead || dmg <= 0.0f) return;

	if (shield > 0.0f)
	{
		float absorbed = std::min(shield, dmg);
		shield -= absorbed; Shake::Add(0.12f);
		dmg -= absorbed; Shake::Add(0.35f);
		if (shield <= 0.0001f)
		{
			shield = 0.0f;
			shieldCooldownTimer = Balance::SHIELD_COOLDOWN;   // 60s recharge starts
		}
	}

	if (dmg > 0.0f)
	{
		health -= dmg;
		if (health <= 0.0f)
		{
			if (hasExtraLife) { health = maxHealth; hasExtraLife = false; }
			else { health = 0.0f; dead = true; }
		}
	}
}

bool Player::TryWaveClear()
{
	if (waveCooldownTimer > 0.0f) return false;
	waveCooldownTimer = Balance::WAVE_CLEAR_COOLDOWN;
	return true;
}

void Player::PowerUpdate(float deltaTime)
{
	// permanent buffs
	fireInterval = std::max(Balance::MIN_FIRE_INTERVAL, baseFireInterval * powf(0.95f, (float)rapidLevel));
	//shotCount = multiShotActive ? 3 : 1;
	shotCount = 1 + multiLevel;

	// shield recharge
	if (shieldCooldownTimer > 0.0f)
	{
		shieldCooldownTimer -= deltaTime;
		if (shieldCooldownTimer <= 0.0f) { shieldCooldownTimer = 0.0f; shield = shieldMax; }
	}

	// wave clear cooldown
	if (waveCooldownTimer > 0.0f)
		waveCooldownTimer = std::max(0.0f, waveCooldownTimer - deltaTime);
}

void Player::StartBurst(float& fireTimer)
{
	if (amountOfShots == 0)
	{
		bulletsToSpawn = masterAmount;
		fireTimer = delayBetweenShots;
	}
	else if (amountOfShots > 0)
	{
		bulletsToSpawn = amountOfShots;
		fireTimer = delayBetweenShots;
	}
}

void Player::UpdateShooting(Vector2 mousePos, std::vector<Bullet>& bullets, float deltaTime, float& fireTimer, int screenWidth, int screenHeight)
{
	if (bulletsToSpawn > 0 && fireTimer >= delayBetweenShots)
	{
		float dx = mousePos.x - pivot.x;
		float dy = mousePos.y - pivot.y;

		float length = sqrtf(dx * dx + dy * dy);

		if (length > 0.0f)
		{
			float baseAngle = aimAngle;

			// ---- fan goes here, replacing the old SpawnBullet(bullets, baseAngle, 500.0f) ----
			float spread = std::max(7.0f, 12.0f - 1.5f * multiLevel) * DEG2RAD;

			for (int i = 0; i < shotCount; i++)
			{
				float offset = (i - (shotCount - 1) / 2.0f) * spread;
				SpawnBullet(bullets, baseAngle + offset, 1200.0f);
			}

			vel.x -= cosf(baseAngle) * Balance::RECOIL_IMPULSE;
			vel.y -= sinf(baseAngle) * Balance::RECOIL_IMPULSE;
		}

		bulletsToSpawn--;
		fireTimer = 0.0f;
	}
}

void Player::DrawPlayer(Texture texture)
{
	Vector2 center = { (v1.x + v2.x + v3.x) / 3.0f,
					   (v1.y + v2.y + v3.y) / 3.0f };

	float angleDeg = atan2f(v1.y - center.y, v1.x - center.x) * RAD2DEG + 90.0f;

	Rectangle src = { 0, 0, (float)texture.width, (float)texture.height };
	Rectangle dest = { center.x, center.y, 70.0f, 90.0f };
	Vector2 origin = { dest.width / 2.0f, dest.height / 2.0f };

	DrawTexturePro(texture, src, dest, origin, angleDeg, WHITE);
}

void Player::HandleMovement(float deltaTime)
{
	// ----- Gather input -----
	Vector2 input = { 0.0f, 0.0f };
	if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) input.x += 1.0f;
	if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) input.x -= 1.0f;
	if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) input.y -= 1.0f;
	if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) input.y += 1.0f;

	Vector2 pad = Pad::Move();
	input.x += pad.x; input.y += pad.y;

	if (Vector2Length(input) > 1.0f) input = Vector2Normalize(input);   // normalized diagonal movement because 
																		// moving diagonally was faster than straight before

	// ----- Steer toward the target velocity. Letting go targets zero, but with weak grip, so you drift. -----
	const float topSpeed = playerSpeed * 60.0f;      // old playerSpeed was px per frame at 60fps
	const bool  steering = Vector2Length(input) > 0.0f;
	const float k = 1.0f - expf(-(steering ? Balance::PLAYER_GRIP : Balance::PLAYER_DRIFT) * deltaTime);

	Vector2 target = Vector2Scale(input, topSpeed);
	vel.x += (target.x - vel.x) * k;
	vel.y += (target.y - vel.y) * k;

	// Move by steering velocity + impulse velocity
	_pos.x += (vel.x + kick.x) * deltaTime;
	_pos.y += (vel.y + kick.y) * deltaTime;

	// Impulses fade out on their own
	const float decay = expf(-Balance::KICK_DRAG * deltaTime);
	kick.x *= decay;
	kick.y *= decay;

	// ----- Bounce off the walls, even while input is held toward them -----
	const float vx = vel.x + kick.x;
	const float vy = vel.y + kick.y;

	if (_pos.x < _radius) { _pos.x = _radius;                
	if (vx < 0) { kick.x = -vx * Balance::WALL_BOUNCE; vel.x = 0.0f; } }
	if (_pos.x > screenWidth - _radius) { _pos.x = screenWidth - _radius;  
	if (vx > 0) { kick.x = -vx * Balance::WALL_BOUNCE; vel.x = 0.0f; } }
	if (_pos.y < _radius) { _pos.y = _radius;                
	if (vy < 0) { kick.y = -vy * Balance::WALL_BOUNCE; vel.y = 0.0f; } }
	if (_pos.y > screenHeight - _radius) { _pos.y = screenHeight - _radius; 
	if (vy > 0) { kick.y = -vy * Balance::WALL_BOUNCE; vel.y = 0.0f; } }
}

void Player::SpawnBullet(std::vector<Bullet>& bullets, float angleRad, float speed)
{
	Bullet b;
	b._pos = v1;                  // tip of the ship
	b._radius = 5.0f;
	b._colour = GREEN; // Set bullet color
	b._vel = { cosf(angleRad) * speed, sinf(angleRad) * speed };
	bullets.push_back(b);
}

void Player::Reset()
{
	_pos = { screenWidth / 2, screenHeight / 2 };
	health = baseHealth;
	maxHealth = baseHealth;
	levelUp = false;
	level = 0;
	EnemyAmt = 5;
	score = 0;
	_exp = 0.0f;
	requiredExp = 100.0f;
	fireInterval = 1.0f;
	damage = DmgBase;
	shieldAmt = 0;
	points = 0;
	rapidFireActive = false;
	rapidFireTimer = 0.0f;
	//multiShotActive = false;
	multiLevel = 0;
	multiShotTimer = 0.0f;
	hasExtraLife = false;
	playerSpeed = 10.0f;
	dead = false; rapidLevel = 0;
	shieldMax = Balance::SHIELD_BASE; shield = shieldMax;
	shieldCooldownTimer = 0.0f; waveCooldownTimer = 0.0f;
}