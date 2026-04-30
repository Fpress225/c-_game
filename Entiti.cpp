#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.hpp>

#include "Entiti.h"


Entiti::Entiti(sf::Texture& texture, sf::Vector2f start_pos, float health)
    : m_health(health),
      m_MaxHealth(health),
      m_pos(start_pos),
      m_size(0.0f, 0.0f),
      m_sprite(texture),
      isAlive(true),
      m_direction(Direction::RIGHT) {}

Entiti::~Entiti() {}

void Entiti::Update(float time) {

}



// сеттеры
void Entiti::setPos(sf::Vector2f& pos) {
    m_pos = pos;
    m_sprite.setPosition(m_pos);
}

void Entiti::setDirection(Direction direction) {m_direction = direction;}

void Entiti::setSprite(sf::Sprite sprite) {m_sprite = sprite;}

// Доп функции
void Entiti::heal(float amount) {
    m_health += amount;
    if (m_health > m_MaxHealth) {
        m_health = m_MaxHealth;
    }
}

void Entiti::take_damage(float amount) {
    m_health -= amount;
    if (m_health <= 0) {
        m_health = 0;
        isAlive = false;
    }
}


// Геттеры
float Entiti::getHealth() const {return m_health; }

float Entiti::getMaxHealth() const {return m_MaxHealth;}

sf::Vector2f Entiti::getSize() const {return m_size;}

sf::Sprite Entiti::getSprite() const {return m_sprite;}

sf::Vector2f Entiti::getPos() const {return m_pos;}

bool Entiti::getIsAlive() const {return isAlive;}

Direction Entiti::getDirection() const {return m_direction;}