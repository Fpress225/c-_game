#pragma once
#include "Entiti.h"

class Player;

class Mob : public Entiti {
private:
    sf::Vector2f m_target_pos;
    float m_attack_cooldown_left = 0.0f;
public:
	Mob(sf::Texture& texture, sf::Vector2f start_pos, float health);
	~Mob();

    void setTargetPos(const sf::Vector2f& target_pos);
    void tryAttackPlayer(Player* player, float dt);
    void Update(float time) override;
};