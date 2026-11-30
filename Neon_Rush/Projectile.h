#pragma once
#include "raylib.h"

#include <cmath>


class Bullet
{
public:
	// ----- DECLERATIONS -----
	//Vector2 _pos;
	//Vector2 _vel;
	//bool _disabled = false;
	//Color _colour = { RED };
	//float _radius;
	//float damage;

	Vector2 _pos{ 0.0f, 0.0f };
	Vector2 _vel{ 0.0f, 0.0f };
	bool _disabled = false;
	Color _colour = { RED };
	float _radius = 5.0f;
	float damage = 0.0f;


	Bullet();
	Bullet(Vector2 startPos, float radius);

	virtual ~Bullet() {};

	virtual void Update(float deltaTime, int screenWidth, int screenHeight);
	virtual void Draw();

private:
	int MAX_BULLETS = 500000;
};