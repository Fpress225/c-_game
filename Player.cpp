#include "Player.h"
#include "PlayerController.h"
#include "Constanti.h"
#include <SFML/Graphics.hpp>
#include <cmath>


Player::Player(sf::Texture& texture, sf::Vector2f start_pos, float health)
    : Entiti(texture, start_pos, health),
      m_state(State::IDLE),
      m_controller(PlayerController::getPlayerController()) {
    const auto texture_size = texture.getSize();
    m_frame_width = static_cast<int>(texture_size.x / 3);
    m_frame_height = static_cast<int>(texture_size.y / 2);
    m_sprite.setTextureRect(sf::IntRect({ 0, 0 }, { m_frame_width, m_frame_height }));

    const float scale = (m_frame_height > 0)
        ? (PLAYER_TARGET_HEIGHT / static_cast<float>(m_frame_height))
        : 1.0f;
    m_sprite.setScale(sf::Vector2f(scale, scale));
    m_size = sf::Vector2f(m_sprite.getGlobalBounds().size.x, m_sprite.getGlobalBounds().size.y);
}

Player::~Player() {}

void Player::Update(float time) {
    if (m_attack_time_left > 0.0f) {
        m_attack_time_left -= time;
        if (m_attack_time_left <= 0.0f) {
            m_attack_time_left = 0.0f;
            m_state = State::IDLE;
        }
    } else {
        m_state = State::IDLE;
        m_controller->controllPlayer(this, time);
    }

    const bool is_attack_state = (m_state == State::ATTACK);
    const float frame_time = is_attack_state ? PLAYER_ATTACK_FRAME_TIME_SEC : PLAYER_RUN_FRAME_TIME_SEC;
    const int row = is_attack_state ? 1 : 0;
    const int frame_count = 3;

    m_animation_timer += time;
    if (m_animation_timer >= frame_time) {
        m_animation_timer = 0.0f;
        m_frame_index = (m_frame_index + 1) % frame_count;
    }

    if (m_state == State::IDLE) {
        m_frame_index = 0;
    }

    m_sprite.setTextureRect(
        sf::IntRect(
            { m_frame_index * m_frame_width, row * m_frame_height },
            { m_frame_width, m_frame_height }
        )
    );

    // Зеркалим спрайт в сторону движения.
    const float base_scale_x = std::abs(m_sprite.getScale().x);
    const float scale_y = m_sprite.getScale().y;
    if (getDirection() == Direction::LEFT) {
        m_sprite.setOrigin(sf::Vector2f(static_cast<float>(m_frame_width), 0.0f));
        m_sprite.setScale(sf::Vector2f(-base_scale_x, scale_y));
    } else {
        m_sprite.setOrigin(sf::Vector2f(0.0f, 0.0f));
        m_sprite.setScale(sf::Vector2f(base_scale_x, scale_y));
    }
    m_sprite.setPosition(m_pos);
}

void Player::setState(State state) {
    m_state = state;
}

State Player::getState() const {
    return m_state;
}

void Player::startAttack() {
    m_state = State::ATTACK;
    m_attack_time_left = PLAYER_ATTACK_FRAME_TIME_SEC * 3.0f;
    m_animation_timer = 0.0f;
    m_frame_index = 0;
}

bool Player::isAttacking() const {
    return m_state == State::ATTACK;
}
