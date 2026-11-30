#include "Collision.h"
#include "Shake.h"

void PlayerProjectileCheck(std::vector<Bullet>& enemyBullets, Player& player, bool& _gameOver, float deltaTime)
{
    for (auto& b : enemyBullets)
    {
        b.Update(deltaTime, screenWidth, screenHeight);

        if (player.shieldAmt <= 0)
        {
            if (!b._disabled && CheckCollisionCircles(b._pos, b._radius, player._pos, player._radius))
            {
                b._disabled = true;
                player.TakeDamage(b.damage);
                if (player.dead) _gameOver = true;
            
            }
        }
        
    }
}

void EnemyProjectileCheck(std::vector<Bullet>& bullets, std::vector<AI_Agent>& enemies,
    std::vector<DeathParticle>& particles, Player& player, int& _score, std::mt19937& gen, float dmg, Sound& EnemyDeath)
{
    // ----- Check once for all bullets -----
    for (size_t i = 0; i < bullets.size(); i++)
    {
        // ----- Ignore Bullet if its not active -----
        if (bullets[i]._disabled) continue;

        // ----- Check once for all enemies -----
        for (size_t j = 0; j < enemies.size(); j++)
        {
            // ----- Ignore Enemy if not active -----
            if (!enemies[j].active) continue;

            if (!enemies[j].CheckOverlapWithOtherAgent(enemies[j]._Pos, bullets[i]._pos,
                enemies[j]._radius, bullets[i]._radius))
                continue;

            bullets[i]._disabled = true;
            enemies[j].setHealth(dmg);

            // Shove the enemy along the bullet's direction; big enemies move less.
            float mass = std::max(1.0f, enemies[j]._radius / 20.0f);
            enemies[j].knock = Vector2Add(enemies[j].knock,
                Vector2Scale(Vector2Normalize(bullets[i]._vel), Balance::KNOCKBACK / mass));

            if (enemies[j].Health <= 0)
            {
                Shake::Add(0.04f);

                SpawnDeathParticles(particles, enemies[j].GetPos(), gen);
                enemies[j].active = false;
                PlaySound(EnemyDeath);

                std::uniform_real_distribution<float> distrib(enemies[j].minExp, enemies[j].maxExp);
                LvlUp(&player, distrib(gen));

                switch (enemies[j].type)
                {
                case EnemyType::Melee:
                    _score += 10; 
                    player.points += enemies[j].pointVal;
                    break;
                case EnemyType::Square:   
                    _score += 40;
                    player.points += enemies[j].pointVal;
                    break;
                case EnemyType::Ranged:   
                    _score += 20;
                    player.points += enemies[j].pointVal;
                    break;
                case EnemyType::Triangle:
                    _score += 30;
                    player.points += enemies[j].pointVal;
                    break;
                case EnemyType::MiniBossH:
                    _score += 70;
                    player.points += enemies[j].pointVal;
                    break;
                case EnemyType::MiniBossSp:
                    _score += 70;
                    player.points += enemies[j].pointVal;
                    break;
                }
            }
            break;
        }
    }
}

void EnemyDamage(bool& gameOver, std::vector<AI_Agent>& enemies, Player& player, Sound& enemyVoice)
{
    for (size_t i = 0; i < enemies.size(); ++i)
    {
        AI_Agent& a = enemies[i];

        if (!a.active) continue;

        Vector2 AIpos1 = a.GetPos();

        if (a.CheckOverlapWithOtherAgent(AIpos1, player._pos, a._radius, player._radius))
        {
            Vector2 away = Vector2Normalize(Vector2Subtract(player._pos, a._Pos));
            player.vel = Vector2Add(player.vel, Vector2Scale(away, Balance::HIT_KNOCK));
            
            player.TakeDamage(a.damage);
            if (player.dead) { PlaySound(enemyVoice); gameOver = true; break; }
        }
    }
}

void ResetCollision(std::vector<AI_Agent>& enemies, std::vector<Bullet>& bullets, std::vector<Bullet>& enemyBullets)
{
    enemies.erase
    (
        std::remove_if(enemies.begin(), enemies.end(), [](const AI_Agent& e) { return !e.active; }),
        enemies.end()
    );

    bullets.erase
    (
        std::remove_if(bullets.begin(), bullets.end(), [](const Bullet& b) { return b._disabled; }),
        bullets.end()
    );

    enemyBullets.erase
    (
        std::remove_if(enemyBullets.begin(), enemyBullets.end(), [](const Bullet& b) { return b._disabled; }),
        enemyBullets.end()
    );
}