#include "Shop.h"

int chosenNum = 0;

int itemCost[6] = { 300, 800, 250, 300, 250, 1200 };

void ApplyToPlayer(Player* player, int chosenNum)
{
    if (!player) return;

    switch (chosenNum)
    {
    case 0:
        if (player->points >= itemCost[chosenNum])
        {
            player->rapidLevel++;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] += 100;
        }
        break;

    case 1:
        if (player->tripleLevel < 3 && player->points >= itemCost[chosenNum])
        {
            player->tripleLevel++;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] += 100;
        }
        else if (player->tripleLevel >= 3)
        {
            std::cout << "Triple Shot is maxed" << std::endl;
        }
        else
        {
            std::cout << "You dont have enough points" << std::endl;
        }
        break;

    case 2:
        if (player->points >= itemCost[chosenNum])
        {
            player->shieldMax += Balance::SHIELD_PER_UPGRADE;
            if (player->shield > 0.0f) player->shield += Balance::SHIELD_PER_UPGRADE;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] += 100;
        }
        else
        {
            std::cout << "You dont have enough points" << std::endl;
        }
        break;

    case 3:
        if (player->points >= itemCost[chosenNum])
        {
            player->damage *= 1.5f;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] += 100;
        }
        else
        {
            std::cout << "You dont have enough points" << std::endl;
        }
        break;

    case 4:
        if (player->points >= itemCost[chosenNum])
        {
            player->playerSpeed *= 1.5f;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] += 100;
        }
        else
        {
            std::cout << "You dont have enough points" << std::endl;
        }
        break;

    case 5:
        if (player->points >= itemCost[chosenNum])
        {
            player->hasExtraLife = true;
            player->points -= itemCost[chosenNum];
            itemCost[chosenNum] += 100;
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
    const int base[6] = { 300, 800, 250, 300, 250, 1200 };
    for (int i = 0; i < 6; i++) itemCost[i] = base[i];
}

void DrawShop(Player* player, Vector2 mousePos, int screenWidth, int screenHeight, const Font& font, int selected)
{
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));

    const char* pts = TextFormat("Points: %d", player->points);
    Vector2 ps = MeasureTextEx(font, pts, 28, 1.0f);
    DrawTextEx(font, pts, { (screenWidth - ps.x) / 2.0f, 40.0f }, 28, 1.0f, GOLD);

    const int   COLS = 3;
    const int   COUNT = 6;
    const float CARD_W = 180.0f;
    const float CARD_H = 200.0f;
    const float GAP = 20.0f;

    int   rows = (COUNT + COLS - 1) / COLS;
    float gridW = COLS * CARD_W + (COLS - 1) * GAP;
    float gridH = rows * CARD_H + (rows - 1) * GAP;
    float startX = (screenWidth - gridW) / 2.0f;
    float startY = (screenHeight - gridH) / 2.0f;

    const char* titles[COUNT] = { "Rapid Fire", "Triple Shot", "Shield", "Damage", "Speed", "Extra Life" };

    for (int i = 0; i < COUNT; i++)
    {
        int col = i % COLS;
        int row = i / COLS;

        float x = startX + col * (CARD_W + GAP);
        float y = startY + row * (CARD_H + GAP);

        Rectangle card = { x,       y,                  CARD_W,       CARD_H };
        Rectangle title = { x + 10,  y + 8,              CARD_W - 20,  30 };
        Rectangle img = { x + 20,  y + 45,             CARD_W - 40,  80 };
        Rectangle button = { x + 20,  y + CARD_H - 50,    CARD_W - 40,  36 };

        DrawRectangleRec(card, DARKGRAY);
        if (i == selected) DrawRectangleLinesEx(card, 4.0f, YELLOW);

        Vector2 ts = MeasureTextEx(font, titles[i], 20, 1.0f);
        DrawTextEx(font, titles[i],
            { title.x + (title.width - ts.x) / 2.0f, title.y + (title.height - ts.y) / 2.0f },
            20, 1.0f, WHITE);

        DrawRectangleRec(img, GRAY);

        bool hover = CheckCollisionPointRec(mousePos, button);
        DrawRectangleRec(button, hover ? RED : MAROON);

        bool Maxed = (i == 1 && player->tripleLevel == 3);

        const char* costLabel = Maxed ? "MAXED" : TextFormat("%d pts", itemCost[i]);
        Vector2 bs = MeasureTextEx(font, costLabel, 18, 1.0f);
        DrawTextEx(font, costLabel,
            { button.x + (button.width - bs.x) / 2.0f, button.y + (button.height - bs.y) / 2.0f },
            18, 1.0f, WHITE);

        if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            ApplyToPlayer(player, i);
    }
}