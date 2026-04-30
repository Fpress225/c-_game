#include "PlayerController.h"
#include "Player.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Constanti.h"


PlayerController* PlayerController::controller = nullptr;

PlayerController::~PlayerController() {
    delete controller;
}

PlayerController* PlayerController::getPlayerController() {
    if (!controller) {
        controller = new PlayerController();
    }

    return controller;
}

void PlayerController::controllPlayer(Player* player, float time) {
    sf::Vector2f updated_pos = player->getPos();
    sf::Vector2f input(0.0f, 0.0f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        input.x -= 1.0f;
        player->setDirection(Direction::LEFT);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        input.x += 1.0f;
        player->setDirection(Direction::RIGHT);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        input.y -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        input.y += 1.0f;
    }

    const float input_length = std::sqrt(input.x * input.x + input.y * input.y);
    if (input_length > 0.0f) {
        input.x /= input_length;
        input.y /= input_length;
        updated_pos.x += input.x * PLAYER_SPEED * time;
        updated_pos.y += input.y * PLAYER_SPEED * time;
        player->setState(State::RUN);
    }

    player->setPos(updated_pos);
}
