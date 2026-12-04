#include "Assets.h"

void Assets::Load()
{
	player = LoadTexture("Textures/IMG_1138.png");
	enemy = LoadTexture("Textures/IMG_1139.png");
	font = LoadFontEx("Fonts/Roboto-Black.ttf", 128, nullptr, 0);

	GenTextureMipmaps(&player);
	GenTextureMipmaps(&enemy);
	GenTextureMipmaps(&font.texture);

	SetTextureFilter(player, TEXTURE_FILTER_TRILINEAR);
	SetTextureFilter(enemy, TEXTURE_FILTER_TRILINEAR);
	SetTextureFilter(font.texture, TEXTURE_FILTER_TRILINEAR);

	if (player.id == 0) TraceLog(LOG_ERROR, "Player Texture Failed to load");
	if (enemy.id == 0) TraceLog(LOG_ERROR, "Enemy Texture Failed to load");
	if (enemyVoice.frameCount == 0) TraceLog(LOG_ERROR, "Enemy Sound failed to load");


	LaserShot = LoadSound("SoundEffects/LaserSound1.mp3");
	SetSoundVolume(LaserShot, 0.5f);

	EnemyDeath = LoadSound("SoundEffects/DeathSound.mp3");
	SetSoundVolume(EnemyDeath, 0.5f);

	Upgrade = LoadSound("SoundEffects/UpgradeSound.mp3");
	SetSoundVolume(Upgrade, 0.5f);

	loaded = true;
}

void Assets::Unload()
{
	if (!loaded) return;

	UnloadTexture(player);
	UnloadTexture(enemy);
	UnloadFont(font);
	UnloadSound(enemyVoice);
	UnloadSound(LaserShot);
	UnloadSound(EnemyDeath);
	UnloadSound(Upgrade);

	loaded = false;
}