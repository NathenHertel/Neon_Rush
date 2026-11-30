#pragma once
#include "raylib.h"
#include <cmath>

// Global screen shake. Call Shake::Add() from anywhere; Main.cpp applies it to the camera.
namespace Shake
{
    
    inline float& Trauma()
    {
        static float t = 0.0f;  // 0..1
        return t;
    }

    inline void Add(float t) { Trauma() = fminf(1.0f, Trauma() + t); }
    inline void Update(float dt) { Trauma() = fmaxf(0.0f, Trauma() - dt * 1.6f); }

    inline Vector2 Offset(float maxPixels)
    {
        const float s = Trauma() * Trauma() * maxPixels;   // squared: small hits barely register, big ones thump
        return { s * GetRandomValue(-100, 100) / 100.0f,
                 s * GetRandomValue(-100, 100) / 100.0f };
    }
}