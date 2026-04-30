#include "Mob.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Constanti.h"
#include "Player.h"

Mob::Mob(sf::Texture& texture, sf::Vector2f start_pos, float health) 
        : Entiti(texture, start_pos, health),
          m_target_pos(start_pos) {
        const auto texture_size = m_sprite.getTextureRect().size;
        const float scale = (texture_size.y > 0)
            ? (MOB_TARGET_HEIGNT / static_cast<float>(texture_size.y))
            : 1.0f;
        m_sprite.setScale(sf::Vector2f(scale, scale));
        m_size = sf::Vector2f(m_sprite.getGlobalBounds().size.x, m_sprite.getGlobalBounds().size.y);
}

Mob::~Mob() {};

void Mob::setTargetPos(const sf::Vector2f& target_pos) {
    m_target_pos = target_pos;
}

void Mob::tryAttackPlayer(Player* player, float dt) {
    if (player == nullptr) {
        return;
    }

    if (m_attack_cooldown_left > 0.0f) {
        m_attack_cooldown_left -= dt;
        if (m_attack_cooldown_left < 0.0f) {
            m_attack_cooldown_left = 0.0f;
        }
    }

    const auto player_bounds = player->getSprite().getGlobalBounds();
    const auto mob_bounds = m_sprite.getGlobalBounds();
    const sf::Vector2f player_center(
        player_bounds.position.x + player_bounds.size.x * 0.5f,
        player_bounds.position.y + player_bounds.size.y * 0.5f
    );
    const sf::Vector2f mob_center(
        mob_bounds.position.x + mob_bounds.size.x * 0.5f,
        mob_bounds.position.y + mob_bounds.size.y * 0.5f
    );

    const float dx = player_center.x - mob_center.x;
    const float dy = player_center.y - mob_center.y;
    const float distance = std::sqrt(dx * dx + dy * dy);
    if (distance <= MOB_ATTACK_RADIUS && m_attack_cooldown_left <= 0.0f) {
        player->take_damage(MOB_ATTACK_DAMAGE);
        m_attack_cooldown_left = MOB_ATTACK_COOLDOWN_SEC;
    }
}

void Mob::Update(float time) {
    const sf::Vector2f to_target(
        m_target_pos.x - m_pos.x,
        m_target_pos.y - m_pos.y
    );
    const float length = std::sqrt(to_target.x * to_target.x + to_target.y * to_target.y);
    if (length > 0.0f) {
        const float step = MOB_SPEED * time;
        const float move_scale = (step < length) ? (step / length) : 1.0f;
        m_pos.x += to_target.x * move_scale;
        m_pos.y += to_target.y * move_scale;
    }
    m_sprite.setPosition(m_pos);
}