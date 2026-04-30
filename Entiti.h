#pragma once

#include <SFML/Graphics.hpp>



enum class Direction : bool {
    LEFT = 0,
    RIGHT = 1
};


class Entiti {
protected:
    float m_health;
    float m_MaxHealth;
    sf::Vector2f m_pos;
    sf::Vector2f m_size;
    sf::Sprite m_sprite;
    bool isAlive;
    Direction m_direction = Direction::RIGHT;
public:
    Entiti(sf::Texture& texture, sf::Vector2f start_pos, float health);

    virtual ~Entiti();
    
    virtual void Update(float time) = 0;
    
    void setPos(sf::Vector2f& pos);
    void setDirection(Direction direction);
    void setSprite(sf::Sprite sprite);

    void heal(float amount);
    void take_damage(float amount);
    
    float getHealth() const;
    float getMaxHealth() const;
    sf::Vector2f getPos() const;
    sf::Vector2f getSize() const;
    sf::Sprite getSprite() const;
    bool getIsAlive() const;
    Direction getDirection() const;
};