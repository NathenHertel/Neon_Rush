#pragma once

#include "raylib.h"
#include "Config.h"
#include "SceneManager.h"
#include "GameContext.h"
#include "GamepadInput.h"
#include "MenuUI.h"

// Full-screen scene (not an overlay).
class MainMenuScene : public Scene
{
    GameContext& ctx;
    bool hasSave = false;
    int selected = 0;
public:
    explicit MainMenuScene(GameContext& c) : ctx(c) {}

    void Update(float) override
    {
        hasSave = FileExists("save.json");
        
        // D-pad moves the highlight (skipping Load Game when there's no save)
        if (Pad::Pressed(GAMEPAD_BUTTON_LEFT_FACE_DOWN)) Step(1);
        if (Pad::Pressed(GAMEPAD_BUTTON_LEFT_FACE_UP))   Step(-1);
        const bool pick = Pad::A();

        if (IsKeyPressed(KEY_ENTER) || Pad::Start() || Clicked(MenuButton(0)) || (pick && selected == 0))
        {
            ctx.startGame(); return;
        }

        if (hasSave && (Clicked(MenuButton(1)) || Pad::Pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT) || (pick && selected == 1)))
        {
            ctx.loadOnStart = true; ctx.startGame(); return;
        }

        if (Clicked(MenuButton(2)) || (pick && selected == 2)) ToggleFullscreenMode();
        if (Clicked(MenuButton(3)) || (pick && selected == 3)) ctx.quit = true;
    }

    void Render() override
    {
        const Font& f = ctx.assets.font;

        const char* title = "NEON RUSH";
        const float fs = 70.0f;
        Vector2 tm = MeasureTextEx(f, title, fs, 1.0f);
        DrawTextEx(f, title, { (screenWidth - tm.x) / 2.0f, screenHeight / 4.0f }, fs, 1.0f, GREEN);

        const char* hint = "Press ENTER to play";
        Vector2 hm = MeasureTextEx(f, hint, 20, 1.0f);
        DrawTextEx(f, hint, { (screenWidth - hm.x) / 2.0f, screenHeight / 4.0f + fs + 10 }, 20, 1.0f, LIGHTGRAY);

        DrawMenuButton(MenuButton(0), "Play", f);
        DrawMenuButton(MenuButton(1), "Load Game", f);
        if (!hasSave) DrawRectangleRec(MenuButton(1), Fade(BLACK, 0.55f));   // greyed out
        DrawMenuButton(MenuButton(2), "Fullscreen", f);
        DrawMenuButton(MenuButton(3), "Quit", f);

        if (Pad::Available())
            DrawRectangleLinesEx(MenuButton(selected), 3.0f, YELLOW);
    }

private:
    void Step(int dir)
    {
        selected = (selected + dir + 4) % 4;
        if (selected == 1 && !hasSave) selected = (selected + dir + 4) % 4;   // skip greyed-out Load
    }
};
