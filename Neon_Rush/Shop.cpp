#include "Shop.h"

int chosenNum = 0;

int itemCost[6] = { 100, 400, 100, 120, 100, 800 };

// Next price: current price x PRICE_GROWTH, rounded to the nearest 10
static int NextCost(int cost)
{
    return ((int)(cost * Balance::PRICE_GROWTH + 5.0f)) / 10 * 10;
}

void ApplyToPlayer(Player* player, int chosenNum)
{
	if (!player) return;

    switch (chosenNum)
    {
    case 0: // Rapid Fire (permanent, stacks)
        if (player->points >= itemCost[chosenNum])
        {
            player->rapidLevel++;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] = NextCost(itemCost[chosenNum]);
        }
        break;

    case 1: // Multi Shot (+1 bullet per level, max 4 levels)
        if (player->multiLevel < 4 && player->points >= itemCost[chosenNum])
        {
            player->multiLevel++;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] = NextCost(itemCost[chosenNum]);
        }
        else if (player->multiLevel >= 4)
        {
            std::cout << "Multi Shot is maxed" << std::endl;
        }
        else
        {
            std::cout << "You dont have enough points" << std::endl;
        }
        break;

    case 2: // Shield (more capacity)
        if (player->points >= itemCost[chosenNum])
        {
            player->shieldMax += Balance::SHIELD_PER_UPGRADE;
            if (player->shield > 0.0f) player->shield += Balance::SHIELD_PER_UPGRADE;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] = NextCost(itemCost[chosenNum]);
        }
        else
        {
            std::cout << "You dont have enough points" << std::endl;
        }
        break;

    case 3: // Damage Boost
        if (player->points >= itemCost[chosenNum])
        {
            player->damage *= 1.25f;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] = NextCost(itemCost[chosenNum]);
        }
        else
        {
            std::cout << "You dont have enough points" << std::endl;    
        }
        break;
    case 4: // Speed Boost
        if (player->points >= itemCost[chosenNum])
        {
            player->playerSpeed *= 1.1f;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] = NextCost(itemCost[chosenNum]);
        }
        else
        {
            std::cout << "You dont have enough points" << std::endl;
        }
        break;
    case 5: // Extra Life
        if (player->points >= itemCost[chosenNum])
        {
            player->hasExtraLife = true;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] = NextCost(itemCost[chosenNum]);
        }
        else
        {
            std::cout << "You dont have enough points" << std::endl;
        }
        break;
	}

}

void ResetShopCosts()
{
    const int base[6] = { 100, 400, 100, 120, 100, 800 };
    for (int i = 0; i < 6; i++) itemCost[i] = base[i];
}

void DrawShop(Player* player, Vector2 mousePos, int screenWidth, int screenHeight, int selected)
{
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));

    const char* pts = TextFormat("Points: %d", player->points);
    DrawText(pts, (screenWidth - MeasureText(pts, 28)) / 2, 40, 28, GOLD);

    const int   COLS = 3;
    const int   COUNT = 6;
    const float CARD_W = 180.0f;
    const float CARD_H = 200.0f;
    const float GAP = 20.0f;

    int   rows = (COUNT + COLS - 1) / COLS;                 // 2
    float gridW = COLS * CARD_W + (COLS - 1) * GAP;
    float gridH = rows * CARD_H + (rows - 1) * GAP;
    float startX = (screenWidth - gridW) / 2.0f;
    float startY = (screenHeight - gridH) / 2.0f;

    const char* titles[COUNT] = { "Rapid Fire", "Multi Shot", "Shield", "Damage", "Speed", "Extra Life" };

    const char* costLabel = TextFormat("%d pts", itemCost[chosenNum]);

    for (int i = 0; i < COUNT; i++)
    {
        int col = i % COLS;       // 0,1,2,0,1,2
        int row = i / COLS;       // 0,0,0,1,1,1

        float x = startX + col * (CARD_W + GAP);
        float y = startY + row * (CARD_H + GAP);

        Rectangle card = { x,       y,                  CARD_W,       CARD_H };
        Rectangle title = { x + 10,  y + 8,              CARD_W - 20,  30 };
        Rectangle img = { x + 20,  y + 45,             CARD_W - 40,  80 };
        Rectangle button = { x + 20,  y + CARD_H - 50,    CARD_W - 40,  36 };

        DrawRectangleRec(card, DARKGRAY);
        if (i == selected) DrawRectangleLinesEx(card, 4.0f, YELLOW);

        int tw = MeasureText(titles[i], 20);
        DrawText(titles[i],
            (int)(title.x + (title.width - tw) / 2),
            (int)(title.y + (title.height - 20) / 2),
            20, WHITE);

        DrawRectangleRec(img, GRAY);

        bool hover = CheckCollisionPointRec(mousePos, button);
        DrawRectangleRec(button, hover ? RED : MAROON);

        const char* costLabel = TextFormat("%d pts", itemCost[i]);
        int bw = MeasureText(costLabel, 18);
        DrawText(costLabel,
            (int)(button.x + (button.width - bw) / 2),
            (int)(button.y + (button.height - 18) / 2),
            18, WHITE);

        if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            ApplyToPlayer(player, i);
    }
}