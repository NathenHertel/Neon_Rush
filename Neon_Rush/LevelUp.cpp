#include "LevelUp.h"

void LvlUp(Player* player, float exp)
{
    player->_exp += exp;

    while (player->_exp >= player->requiredExp)
    {
        player->_exp -= player->requiredExp;
        player->requiredExp *= Balance::EXP_GROWTH;

        player->level += 1;
        player->maxHealth += Balance::HP_PER_LEVEL;
        player->health = std::min(player->maxHealth, player->health + Balance::HEAL_PER_LEVEL);

        player->levelUp = true;
    }
}

void DrawLevelUpMenu(Player* player, Vector2 mousePos, int screenWidth, int screenHeight, Font font, int selected)
{
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));

    const char* titles[3] = { "Health", "Damage", "Attack Speed" };

    const float cardW = 240.0f, cardH = 350.0f, gap = 40.0f;
    const float totalW = 3 * cardW + 2 * gap;                 // 800
    const float startX = (screenWidth - totalW) / 2.0f;
    const float startY = (screenHeight - cardH) / 2.0f;

    for (int i = 0; i < 3; i++)
    {
        float x = startX + i * (cardW + gap);

        Rectangle card = { x,      startY,         cardW, cardH };
        Rectangle title = { x + 15, startY + 10.0f, 210.0f, 55.0f };
        Rectangle img = { x + 30, startY + 75.0f, 180.0f, 195.0f };
        Rectangle button = { x + 40, startY + 290.0f, 160.0f, 45.0f };


        DrawRectangleRec(card, DARKGRAY);
        if (i == selected) DrawRectangleLinesEx(card, 4.0f, YELLOW);

        Vector2 ts = MeasureTextEx(font, titles[i], 30, 1.0f);
        DrawTextEx(font, titles[i],
            { title.x + (title.width - ts.x) / 2, title.y + (title.height - ts.y) / 2 },
            30, 1.0f, WHITE);

        DrawRectangleRec(img, GRAY);

        bool hover = CheckCollisionPointRec(mousePos, button);
        DrawRectangleRec(button, hover ? RED : MAROON);

        Vector2 bs = MeasureTextEx(font, "Pick", 24, 1.0f);
        DrawTextEx(font, "Pick",
            { button.x + (button.width - bs.x) / 2, button.y + (button.height - bs.y) / 2 },
            24, 1.0f, WHITE);

        // Find Which Button is pressed for level up option
        if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            ApplyUpgrade(player, i);
        }
    }
}

void ApplyUpgrade(Player* player, int index)
{
    switch (index)
    {
    case 0: // Health
        player->maxHealth = player->maxHealth + 10.0f;
        player->health = player->maxHealth; // Heal On Level Up

        if (player->level % 3 == 0)
        {
            player->EnemyAmt = player->EnemyAmt + 1;
        }


        player->levelUp = false; // Reset status of needed to be leveled up
        break;
    case 1: // Damage
        player->health = player->maxHealth;
        player->damage = player->damage + 5;

        if (player->level % 3 == 0)
        {
            player->EnemyAmt = player->EnemyAmt + 1;
        }

        player->levelUp = false;
        break;
    case 2: // Attack Speed
        player->health = player->maxHealth;
        player->baseFireInterval = std::max(0.1f, player->baseFireInterval - 0.05f);

        if (player->level % 3 == 0)
        {
            player->EnemyAmt = player->EnemyAmt + 1;
        }

        player->levelUp = false;
        break;
    }
}