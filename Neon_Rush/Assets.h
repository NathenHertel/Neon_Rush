#pragma once
#include "raylib.h"

struct Assets
{
	Texture player{};
	Texture enemy{};
	Font    font{};
	Sound enemyVoice{};
	Sound LaserShot{};
	Sound EnemyDeath{};
	Sound BackRound{};
	Sound Upgrade{};

	void Load();
	void Unload();

private:
	bool loaded = false;
};