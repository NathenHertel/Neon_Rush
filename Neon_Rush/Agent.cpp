#include "Agent.h"
#include "Config.h"

AI_Agent::AI_Agent()
{
	_Pos = Vector2{ 0, 0 };
}

AI_Agent::AI_Agent(Vector2 pos, float radius, Color colour) :
	_Pos{ pos },
	_radius{ radius },
	_colour{ colour },
	active{ true }
{

}

void AI_Agent::SetPos(Vector2 pos)
{
	_Pos = pos;
}

Vector2 AI_Agent::GetPos()
{
	return _Pos;
}

void AI_Agent::Update(float deltaTime, Vector2 playerPos, std::vector<AI_Agent>& Enemies, std::vector<Bullet>& EnemyBullets)
{
	for (auto& enemy : Enemies)
	{
		enemy.speedMultiplier = 1.0f;
		enemy.healthMultiplier = 1.0f;
		if (enemy.hpBarTimer > 0.0f) enemy.hpBarTimer -= deltaTime;
	}

	for (auto& enemy : Enemies)
	{
		if (!enemy.active) continue;
		if (enemy.type == EnemyType::MiniBossSp)
			enemy.SpeedAura(Enemies);
		if (enemy.type == EnemyType::MiniBossH)
			enemy.HealthAura(Enemies);
	}

	for (auto& enemy : Enemies)
	{
		if (!enemy.active) continue;

		enemy._Pos = Vector2Add(enemy._Pos, Vector2Scale(enemy.knock, deltaTime));
		enemy.knock = Vector2Scale(enemy.knock, expf(-Balance::KNOCK_DRAG * deltaTime));

		switch (enemy.type)
		{
		case EnemyType::Ranged:
			enemy.ShootAtPlayer(playerPos, deltaTime, EnemyBullets);
			break;
		case EnemyType::Melee:
		case EnemyType::Square:
		case EnemyType::Triangle:
		case EnemyType::MiniBossH:
		case EnemyType::MiniBossSp:
			enemy.MoveToPlayer(playerPos, enemy.maxSpeed * enemy.speedMultiplier, deltaTime);
			break;
		}
		
		// ----- Bounce off the walls ----
		const float vx = enemy.vel.x + enemy.knock.x;
		const float vy = enemy.vel.y + enemy.knock.y;
		const float r = enemy._radius;
		const float b = Balance::ENEMY_WALL_BOUNCE;

		if (enemy._Pos.x < r) { enemy._Pos.x = r;                if (vx < 0) { enemy.knock.x = -vx * b; enemy.vel.x = 0.0f; } }
		if (enemy._Pos.x > screenWidth - r) { enemy._Pos.x = screenWidth - r;  if (vx > 0) { enemy.knock.x = -vx * b; enemy.vel.x = 0.0f; } }
		if (enemy._Pos.y < r) { enemy._Pos.y = r;                if (vy < 0) { enemy.knock.y = -vy * b; enemy.vel.y = 0.0f; } }
		if (enemy._Pos.y > screenHeight - r) { enemy._Pos.y = screenHeight - r; if (vy > 0) { enemy.knock.y = -vy * b; enemy.vel.y = 0.0f; } }
	}

	for (size_t i = 0; i < Enemies.size(); ++i)
	{
		for (size_t j = i + 1; j < Enemies.size(); ++j)
		{
			AI_Agent& a = Enemies[i];
			AI_Agent& b = Enemies[j];

			Vector2 AIpos1 = a.GetPos();
			Vector2 AIpos2 = b.GetPos();

			if (a.CheckOverlapWithOtherAgent(AIpos1, AIpos2, a._radius, b._radius))
			{
				a.CollisionWithOtherAgent(AIpos1, AIpos2, a._radius, b._radius);

				a.SetPos(AIpos1);
				b.SetPos(AIpos2);
			}
		}
	}
}

void AI_Agent::MoveToPlayer(Vector2& targetPos, float speed, float deltaTime)
{
	if (Vector2Distance(_Pos, targetPos) > 2.0f)
	{
		Vector2 dir = Vector2Normalize(Vector2Subtract(targetPos, _Pos));
		Vector2 desired = Vector2Scale(dir, speed);

		// Per-type turning: low = wide swooping arcs, high = tight tracking.
		float turn = 4.0f;
		if (type == EnemyType::Triangle) turn = 2.5f;   // fast darters overshoot and swoop
		if (type == EnemyType::Square)   turn = 6.0f;

		float k = 1.0f - expf(-turn * deltaTime);
		vel = Vector2Add(vel, Vector2Scale(Vector2Subtract(desired, vel), k));
	}
		_Pos = Vector2Add(_Pos, Vector2Scale(vel, deltaTime));
}

void AI_Agent::ShootAtPlayer(Vector2& targetPos, float deltaTime, std::vector<Bullet>& EnemyBullets)
{
	shootTimer += deltaTime;
	if (shootTimer < shootInterval) return;
	if (Vector2Distance(_Pos, targetPos) <= 2.0f) return;

	shootTimer = 0.0f;

	Bullet newBullet;
	Vector2 direction = Vector2Normalize(Vector2Subtract(targetPos, _Pos));

	newBullet._pos = _Pos;
	newBullet._radius = 5.0f;
	newBullet._vel = Vector2Scale(direction, bulletSpeed);
	newBullet.damage = damage;

	EnemyBullets.push_back(newBullet);
}

bool AI_Agent::CheckOverlapWithOtherAgent(Vector2& selfPos, Vector2& otherPos, float selfRadius, float otherRadius)
{
	float dx = otherPos.x - selfPos.x;
	float dy = otherPos.y - selfPos.y;
	float radiusSum = selfRadius + otherRadius;

	return (dx * dx + dy * dy) < (radiusSum * radiusSum);
}

void AI_Agent::Scaling()
{
	Health *= 1.05f;
	damage *= 1.01f;

	minExp *= 1.01f;
	maxExp *= 1.01f;
}

void AI_Agent::ApplyDifficulty(int level)
{
	Health *= Balance::EnemyHealthMul(level);
	maxHealth = Health;
	damage *= Balance::EnemyDamageMul(level);
	bulletSpeed *= Balance::ProjectileSpeedMul(level);
	shootInterval *= Balance::ShootIntervalMul(level);
}

void AI_Agent::SpeedAura(std::vector<AI_Agent>& Enemies)
{
	for (auto& other : Enemies)
	{
		if (!other.active || &other == this) continue;

		float dx = other._Pos.x - _Pos.x;
		float dy = other._Pos.y - _Pos.y;
		float r = auraRadius + other._radius;

		//if (dx * dx + dy * dy < r * r)
		//	other.speedBonus += 50.0f;

		if (dx * dx + dy * dy < r * r)
		{
			other.speedMultiplier = std::max(other.speedMultiplier, auraSpeedBoost);
		}
	}
}

void AI_Agent::HealthAura(std::vector<AI_Agent>& Enemies)
{
	for (auto& other : Enemies)
	{
		if (!other.active || &other == this) continue;

		float dx = other._Pos.x - _Pos.x;
		float dy = other._Pos.y - _Pos.y;
		float r = auraRadius + other._radius;

		//if (dx * dx + dy * dy < r * r)
		//	other.speedBonus += 50.0f;

		if (dx * dx + dy * dy < r * r)
		{
			other.healthMultiplier = std::max(other.healthMultiplier, auraHealthBoost);
		}
	}
}

void AI_Agent::CollisionWithOtherAgent(Vector2& selfPos, Vector2& otherPos, float selfRadius, float otherRadius)
{
	float dx = otherPos.x - selfPos.x;
	float dy = otherPos.y - selfPos.y;

	float distance = sqrtf(dx * dx + dy * dy);
	float overlap = (selfRadius + otherRadius) - distance;

	if (overlap <= 0.0f)
		return;

	float nx, ny;
	if (distance > 0.0001f)
	{
		nx = dx / distance;
		ny = dy / distance;
	}
	else
	{
		nx = 1.0f;
		ny = 0.0f;
	}

	float push = overlap * 0.5f;
	selfPos.x -= nx * push;
	selfPos.y -= ny * push;
	otherPos.x += nx * push;
	otherPos.y += ny * push;
}

void AI_Agent::Draw(Texture texture, int screenWidth, int screenHeight)
{
	Rectangle src = { 0, 0, (float)texture.width, (float)texture.height };
	
	float destWidth = _radius * 3.0f;
	float destHeight = _radius * 3.0f;

	Rectangle destRec =
	{
		_Pos.x,
		_Pos.y,
		destWidth,
		destHeight
	};

	Vector2 origin = { destWidth / 2.0f, destHeight / 2.0f };

	DrawTexturePro(texture, src, destRec, origin, 0.0f, WHITE);
}

void AI_Agent::drawAura()
{
	Color c = (type == EnemyType::MiniBossH) ? GREEN : YELLOW;
	DrawCircleV(_Pos, auraRadius, Fade(c, 0.1f));
	DrawCircleLinesV(_Pos, auraRadius, c);
}

void AI_Agent::DrawSquare()
{
	float side = _radius * 2.0f;

	DrawRectangleV(
		{ _Pos.x - _radius, _Pos.y - _radius },
		{ side, side }, _colour
	);
}

void AI_Agent::setHealth(float dmg)
{
	Health = Health - (dmg / healthMultiplier);
	hpBarTimer = 2.0f;
}

void AI_Agent::DrawHealthBar()
{
	if (hpBarTimer <= 0.0f || maxHealth <= 0.0f) return;

	const float frac = Clamp(Health / maxHealth, 0.0f, 1.0f);
	const float a = fminf(1.0f, hpBarTimer / 0.5f); // fades out over the last half second

	// Draw a health bar below the enemy, with color based on health fraction
	const bool textured = (type == EnemyType::Melee || type == EnemyType::Ranged);
	const float below = (textured ? _radius * 1.5f : _radius) + 6.0f;

	const float w = _radius * 2.0f;
	Rectangle bar = { _Pos.x - w / 2.0f, _Pos.y + below, w, 5.0f };

	Color fill = frac > 0.5f ? GREEN : (frac > 0.25f ? ORANGE : RED);

	DrawRectangleRec(bar, Fade(BLACK, 0.7f * a));
	DrawRectangleRec({ bar.x, bar.y, bar.width * frac, bar.height }, Fade(fill, a));
	DrawRectangleLinesEx(bar, 1.0f, Fade(WHITE, 0.6f * a));
}

void AI_Agent::DrawTriangle()
{
	Vector2 a = { _Pos.x, _Pos.y - _radius };
	Vector2 b = { _Pos.x - _radius, _Pos.y + _radius };
	Vector2 c = { _Pos.x + _radius, _Pos.y + _radius };
	::DrawTriangle(a, b, c, _colour);
}