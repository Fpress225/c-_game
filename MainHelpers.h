#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>
#include "Constanti.h"
#include "Mob.h"
#include "Player.h"
#include "Textures.h"

namespace main_helpers {
    // Проверяет, пересекаются ли границы объекта с любой стеной.
    inline bool intersects_wall(const sf::FloatRect& bounds, const std::vector<sf::FloatRect>& walls) {
        for (const auto& wall : walls) {
            if (bounds.findIntersection(wall).has_value()) {
                return true;
            }
        }
        return false;
    }

    // Создает прямоугольную кнопку с заданным размером, позицией и цветом.
    inline sf::RectangleShape make_button(const sf::Vector2f& size, const sf::Vector2f& position, const sf::Color& color) {
        sf::RectangleShape button(size);
        button.setPosition(position);
        button.setFillColor(color);
        return button;
    }

    // Проверяет одиночный клик ЛКМ по кнопке в текущем кадре.
    inline bool is_new_left_click_on_button(
        sf::RenderWindow& window,
        bool is_lmb_pressed,
        bool was_lmb_pressed,
        const sf::RectangleShape& button
    ) {
        if (!is_lmb_pressed || was_lmb_pressed) {
            return false;
        }
        const auto mouse_pixel = sf::Mouse::getPosition(window);
        const sf::Vector2f mouse_pos(static_cast<float>(mouse_pixel.x), static_cast<float>(mouse_pixel.y));
        return button.getGlobalBounds().contains(mouse_pos);
    }

    // Создает sf::Text для UI с единым набором параметров.
    inline sf::Text make_ui_text(
        const std::string& text,
        unsigned int character_size,
        const sf::Vector2f& position,
        const sf::Color& color
    ) {
        sf::Text ui_text(textures::ui_font);
        ui_text.setString(text);
        ui_text.setCharacterSize(character_size);
        ui_text.setFillColor(color);
        ui_text.setPosition(position);
        return ui_text;
    }

    // Рисует повторяющийся тайловый пол на весь размер окна.
    inline void draw_tiled_floor(sf::RenderWindow& window, const sf::Vector2u& window_size) {
        const auto floor_texture_size = textures::floor_texture.getSize();
        if (floor_texture_size.x == 0 || floor_texture_size.y == 0) {
            return;
        }

        sf::Sprite floor_tile(textures::floor_texture);
        for (unsigned int y = 0; y < window_size.y; y += floor_texture_size.y) {
            for (unsigned int x = 0; x < window_size.x; x += floor_texture_size.x) {
                floor_tile.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
                window.draw(floor_tile);
            }
        }
    }

    // Обрабатывает отладочные клавиши: K - моб, L - урон, H - лечение.
    inline void handle_debug_hotkeys(
        Player* player,
        std::vector<std::unique_ptr<Mob>>& mobs,
        bool& was_k_pressed,
        bool& was_l_pressed,
        bool& was_h_pressed
    ) {
        const bool is_k_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::K);
        if (is_k_pressed && !was_k_pressed && mobs.size() < MAX_MOBS) {
            mobs.push_back(std::make_unique<Mob>(textures::mob_texture, player->getPos(), START_HP));
        }
        was_k_pressed = is_k_pressed;

        const bool is_l_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L);
        if (is_l_pressed && !was_l_pressed) {
            player->take_damage(5.0f);
        }
        was_l_pressed = is_l_pressed;

        const bool is_h_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::H);
        if (is_h_pressed && !was_h_pressed) {
            player->heal(3.0f);
        }
        was_h_pressed = is_h_pressed;
    }
}
