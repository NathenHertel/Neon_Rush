#pragma once

#include "raylib.h"
#include "Player.h"
#include "Assets.h"

void ApplyToPlayer(Player* player, int chosenNum);
void DrawShop(Player* player, Vector2 mousePos, int screenWidth, int screenHeight, const Font& font, int selected = -1);
void ResetShopCosts();