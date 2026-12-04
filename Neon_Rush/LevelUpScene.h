#pragma once

#include "raylib.h"
#include "Config.h"
#include "Player.h"
#include "LevelUp.h"
#include "EnemySpawning.h"
#include "SceneManager.h"
#include "GamepadInput.h"

class LevelUpScene : public Scene
{
    Player& player;
    EnemySpawner& spawner;
    Font font;

    int selected = 0;

public:
    LevelUpScene(Player& p, EnemySpawner& s, Font f)
        : player(p), spawner(s), font(f) {
    }

    bool IsOverlay() const override { return true; }

    void Update(float) override
    {
        if (Pad::Available())
        {
            if (Pad::Pressed(GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) selected = (selected + 1) % 3;
            if (Pad::Pressed(GAMEPAD_BUTTON_LEFT_FACE_LEFT))  selected = (selected + 2) % 3;

            if (Pad::A()) ApplyUpgrade(&player, selected);
        }

        if (!player.levelUp)
        {
            spawner.Reset(player.EnemyAmt);
            scenes->Pop();
        }
    }

    void Render() override
    {
        DrawLevelUpMenu(&player, GetMousePosition(), screenWidth, screenHeight, font,
            Pad::Available() ? selected : -1);
    }
};