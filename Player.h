#pragma once
#include "Entiti.h"

class PlayerController;

enum class State {
	IDLE,	
	RUN,
    ATTACK
};

class Player : public Entiti {
private:
	State m_state;
	PlayerController* m_controller;
    int m_frame_width = 0;
    int m_frame_height = 0;
    int m_frame_index = 0;
    float m_animation_timer = 0.0f;
    float m_attack_time_left = 0.0f;
public:
	Player(sf::Texture& texture, sf::Vector2f start_pos, float health);
	~Player();

	void Update(float time) override;

	void setState(State state);
	State getState() const;
    void startAttack();
    bool isAttacking() const;
};
