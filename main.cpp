#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>
#include "Constanti.h"
#include "MainHelpers.h"
#include "Player.h"
#include "Mob.h"    
#include "Textures.h"

struct DamageText {
    sf::Vector2f position;
    int value = 0;
    float lifetime = DAMAGE_TEXT_LIFETIME_SEC;
};

int main() {
    // Настройка окна и курсора.
    const sf::VideoMode desktop_mode = sf::VideoMode::getDesktopMode();
    bool is_fullscreen = true;
    sf::RenderWindow window(desktop_mode, "igra", sf::Style::None);
    window.setPosition({0, 0});
    window.setMouseCursorGrabbed(false);
    window.setMouseCursorVisible(true);

    textures::setTextures();

    // Инициализация игрока и спавн по центру экрана.
    Player* player = new Player(textures::player_texture, sf::Vector2f(0.0f, 0.0f), START_HP);
    const auto startup_window_size = window.getSize();
    const auto player_bounds = player->getSprite().getGlobalBounds();
    sf::Vector2f centered_spawn(
        static_cast<float>(startup_window_size.x) * 0.5f - player_bounds.size.x * 0.5f,
        static_cast<float>(startup_window_size.y) * 0.5f - player_bounds.size.y * 0.5f
    );
    player->setPos(centered_spawn);

    // Контейнеры во время игры и геометрия мира.
    std::vector<std::unique_ptr<Mob>> mobs;
    std::vector<DamageText> damage_texts;
    constexpr float WALL_MARGIN = 60.0f;
    constexpr float WALL_THICKNESS = 20.0f;
    const float world_width = static_cast<float>(startup_window_size.x);
    const float world_height = static_cast<float>(startup_window_size.y);
    const std::vector<sf::FloatRect> walls = {
        {{WALL_MARGIN, WALL_MARGIN}, {world_width - WALL_MARGIN * 2.0f, WALL_THICKNESS}},
        {{WALL_MARGIN, world_height - WALL_MARGIN - WALL_THICKNESS}, {world_width - WALL_MARGIN * 2.0f, WALL_THICKNESS}},
        {{WALL_MARGIN, WALL_MARGIN}, {WALL_THICKNESS, world_height - WALL_MARGIN * 2.0f}},
        {{world_width - WALL_MARGIN - WALL_THICKNESS, WALL_MARGIN}, {WALL_THICKNESS, world_height - WALL_MARGIN * 2.0f}}
    };
    const auto resolve_mob_overlaps = [&mobs]() {
        for (size_t i = 0; i < mobs.size(); ++i) {
            for (size_t j = i + 1; j < mobs.size(); ++j) {
                const auto a_bounds = mobs[i]->getSprite().getGlobalBounds();
                const auto b_bounds = mobs[j]->getSprite().getGlobalBounds();

                const sf::Vector2f a_center(
                    a_bounds.position.x + a_bounds.size.x * 0.5f,
                    a_bounds.position.y + a_bounds.size.y * 0.5f
                );
                const sf::Vector2f b_center(
                    b_bounds.position.x + b_bounds.size.x * 0.5f,
                    b_bounds.position.y + b_bounds.size.y * 0.5f
                );

                const float a_radius = std::min(a_bounds.size.x, a_bounds.size.y) * 0.5f;
                const float b_radius = std::min(b_bounds.size.x, b_bounds.size.y) * 0.5f;
                const float min_distance = a_radius + b_radius;

                float dx = b_center.x - a_center.x;
                float dy = b_center.y - a_center.y;
                float distance_sq = dx * dx + dy * dy;

                if (distance_sq >= min_distance * min_distance) {
                    continue;
                }

                float distance = std::sqrt(distance_sq);
                if (distance < 0.001f) {
                    dx = 1.0f;
                    dy = 0.0f;
                    distance = 1.0f;
                }

                const float overlap = min_distance - distance;
                const float nx = dx / distance;
                const float ny = dy / distance;
                const float push_x = nx * overlap * 0.5f;
                const float push_y = ny * overlap * 0.5f;

                sf::Vector2f a_pos = mobs[i]->getPos();
                sf::Vector2f b_pos = mobs[j]->getPos();
                a_pos.x -= push_x;
                a_pos.y -= push_y;
                b_pos.x += push_x;
                b_pos.y += push_y;
                mobs[i]->setPos(a_pos);
                mobs[j]->setPos(b_pos);
            }
        }
    };
    // Флаги ввода/состояния для одиночных нажатий и переключателей.
    bool is_paused = false;
    bool was_k_pressed = false;
    bool was_l_pressed = false;
    bool was_escape_pressed = false;
    bool was_lmb_pressed = false;
    bool was_rmb_pressed = false;
    bool was_h_pressed = false;
    bool window_has_focus = true;
    float attack_cooldown_left = 0.0f;
    Mob* selected_mob = nullptr;

    // Главный игровой цикл.
    sf::Clock clock;
    while (window.isOpen()) {
        // Тайминг кадра.
        const float dt = clock.restart().asSeconds();
        if (attack_cooldown_left > 0.0f) {
            attack_cooldown_left -= dt;
            if (attack_cooldown_left < 0.0f) {
                attack_cooldown_left = 0.0f;
            }
        }
        // Системные события окна.
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key_pressed = event->getIf<sf::Event::KeyPressed>()) {
                if (key_pressed->code == sf::Keyboard::Key::F11) {
                    is_fullscreen = !is_fullscreen;
                    const auto style = is_fullscreen ? sf::Style::None : sf::Style::Default;
                    window.create(desktop_mode, "igra", style);
                    if (is_fullscreen) {
                        window.setPosition({0, 0});
                    }
                    window.setMouseCursorGrabbed(false);
                    window.setMouseCursorVisible(true);
                    window_has_focus = true;
                    // После пересоздания окна сбрасываем edge-триггеры, чтобы не было ложных кликов/паузы.
                    was_lmb_pressed = false;
                    was_rmb_pressed = false;
                    was_escape_pressed = false;
                    continue;
                }
            } else if (event->is<sf::Event::FocusLost>()) {
                window_has_focus = false;
                if (player->getHealth() > 0.0f) {
                    is_paused = true;
                }
                // Сбрасываем "одноразовые" нажатия, чтобы не было ложных кликов после возврата.
                was_lmb_pressed = false;
                was_rmb_pressed = false;
                was_escape_pressed = false;
            } else if (event->is<sf::Event::FocusGained>()) {
                window_has_focus = true;
            }
        }

        // Экранные координаты для UI.
        const auto window_size = window.getSize();
        const sf::Vector2f screen_center(
            static_cast<float>(window_size.x) * 0.5f,
            static_cast<float>(window_size.y) * 0.5f
        );

        // Кнопки меню паузы.
        const sf::RectangleShape continue_button = main_helpers::make_button(
            sf::Vector2f(320.0f, 70.0f),
            sf::Vector2f(screen_center.x - 160.0f, screen_center.y - 95.0f),
            sf::Color(70, 70, 70, 240)
        );
        const sf::RectangleShape exit_button = main_helpers::make_button(
            sf::Vector2f(320.0f, 70.0f),
            sf::Vector2f(screen_center.x - 160.0f, screen_center.y + 5.0f),
            sf::Color(120, 40, 40, 240)
        );

        // Кнопки меню смерти.
        const sf::RectangleShape respawn_button = main_helpers::make_button(
            sf::Vector2f(320.0f, 70.0f),
            sf::Vector2f(screen_center.x - 160.0f, screen_center.y - 95.0f),
            sf::Color(40, 100, 60, 240)
        );
        const sf::RectangleShape death_exit_button = main_helpers::make_button(
            sf::Vector2f(320.0f, 70.0f),
            sf::Vector2f(screen_center.x - 160.0f, screen_center.y + 5.0f),
            sf::Color(120, 40, 40, 240)
        );

        // Состояние смерти имеет приоритет над паузой и режимом ввода.
        const bool is_dead = player->getHealth() <= 0.0f;
        if (is_dead) {
            is_paused = false;
            window.setMouseCursorGrabbed(false);
            window.setMouseCursorVisible(true);
            selected_mob = nullptr;
        }

        // Переключение паузы (отключено, если игрок мертв).
        const bool is_escape_pressed = window_has_focus && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape);
        if (!is_dead && is_escape_pressed && !was_escape_pressed) {
            is_paused = !is_paused;
            window.setMouseCursorGrabbed(false);
            window.setMouseCursorVisible(true);
        }
        was_escape_pressed = is_escape_pressed;

        // Маршрутизация ввода по состоянию: смерть, пауза или геймплей.
        const bool is_lmb_pressed = window_has_focus && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
        const bool is_rmb_pressed = window_has_focus && sf::Mouse::isButtonPressed(sf::Mouse::Button::Right);
        if (is_dead) {
            if (main_helpers::is_new_left_click_on_button(window, is_lmb_pressed, was_lmb_pressed, respawn_button)) {
                // Возрождение: создаем игрока заново и сбрасываем боевое состояние.
                delete player;
                player = new Player(textures::player_texture, sf::Vector2f(0.0f, 0.0f), START_HP);
                player->setPos(centered_spawn);
                mobs.clear();
                damage_texts.clear();
                selected_mob = nullptr;
                window.setMouseCursorGrabbed(false);
                window.setMouseCursorVisible(true);
            } else if (main_helpers::is_new_left_click_on_button(window, is_lmb_pressed, was_lmb_pressed, death_exit_button)) {
                window.close();
            }
        } else if (is_paused) {
            if (main_helpers::is_new_left_click_on_button(window, is_lmb_pressed, was_lmb_pressed, continue_button)) {
                is_paused = false;
                window.setMouseCursorGrabbed(false);
                window.setMouseCursorVisible(true);
            } else if (main_helpers::is_new_left_click_on_button(window, is_lmb_pressed, was_lmb_pressed, exit_button)) {
                window.close();
            }
        } else {
            // Горячие клавиши геймплея / отладочные действия.
            main_helpers::handle_debug_hotkeys(player, mobs, was_k_pressed, was_l_pressed, was_h_pressed);

            if (is_rmb_pressed && !was_rmb_pressed) {
                selected_mob = nullptr;
                const sf::Vector2i mouse_pixel_pos = sf::Mouse::getPosition(window);
                const sf::Vector2f mouse_world_pos(
                    static_cast<float>(mouse_pixel_pos.x),
                    static_cast<float>(mouse_pixel_pos.y)
                );

                for (auto& mob : mobs) {
                    if (mob->getSprite().getGlobalBounds().contains(mouse_world_pos)) {
                        selected_mob = mob.get();
                        break;
                    }
                }
            }


            // Ближняя атака с проверкой радиуса.
            if (is_lmb_pressed && !was_lmb_pressed && attack_cooldown_left <= 0.0f) {
                player->startAttack();
                attack_cooldown_left = ATTACK_COOLDOWN_SEC;
                const auto player_bounds = player->getSprite().getGlobalBounds();
                const sf::Vector2f player_center(
                    player_bounds.position.x + player_bounds.size.x * 0.5f,
                    player_bounds.position.y + player_bounds.size.y * 0.5f
                );

                for (auto& mob : mobs) {
                    const auto mob_bounds = mob->getSprite().getGlobalBounds();
                    const sf::Vector2f mob_center(
                        mob_bounds.position.x + mob_bounds.size.x * 0.5f,
                        mob_bounds.position.y + mob_bounds.size.y * 0.5f
                    );

                    const float dx = mob_center.x - player_center.x;
                    const float dy = mob_center.y - player_center.y;
                    const float distance = std::sqrt(dx * dx + dy * dy);

                    if (distance <= ATTACK_RADIUS) {
                        mob->take_damage(ATTACK_DAMAGE);

                        if (textures::ui_font_loaded) {
                            DamageText dmg_text;
                            dmg_text.value = static_cast<int>(ATTACK_DAMAGE);
                            dmg_text.position = sf::Vector2f(
                                mob_bounds.position.x - 16.0f,
                                mob_bounds.position.y
                            );
                            damage_texts.push_back(dmg_text);
                        }
                    }
                }
            }

            // Движение игрока и разрешение коллизий со стенами по осям.
            const sf::Vector2f prev_player_pos = player->getPos();
            player->Update(dt);
            const sf::Vector2f moved_player_pos = player->getPos();

            sf::Vector2f resolved_player_pos = prev_player_pos;
            sf::Sprite player_test_sprite = player->getSprite();

            sf::Vector2f test_pos = prev_player_pos;
            test_pos.x = moved_player_pos.x;
            player_test_sprite.setPosition(test_pos);
            if (!main_helpers::intersects_wall(player_test_sprite.getGlobalBounds(), walls)) {
                resolved_player_pos.x = moved_player_pos.x;
            }

            test_pos = resolved_player_pos;
            test_pos.y = moved_player_pos.y;
            player_test_sprite.setPosition(test_pos);
            if (!main_helpers::intersects_wall(player_test_sprite.getGlobalBounds(), walls)) {
                resolved_player_pos.y = moved_player_pos.y;
            }

            player->setPos(resolved_player_pos);

            // Обновление сущностей (например, мобов).
            for (auto& mob : mobs) {
                mob->setTargetPos(player->getPos());
                mob->Update(dt);
                mob->tryAttackPlayer(player, dt);
            }
            resolve_mob_overlaps();
        }
        was_lmb_pressed = is_lmb_pressed;
        was_rmb_pressed = is_rmb_pressed;

        // Жизненный цикл всплывающего текста урона.
        for (auto& damage_text : damage_texts) {
            damage_text.lifetime -= dt;
            damage_text.position.y -= DAMAGE_TEXT_RISE_SPEED * dt;
        }
        damage_texts.erase(
            std::remove_if(
                damage_texts.begin(),
                damage_texts.end(),
                [](const DamageText& dmg) { return dmg.lifetime <= 0.0f; }
            ),
            damage_texts.end()
        );

        // Очистка мертвых/устаревших объектов.
        mobs.erase(
            std::remove_if(
                mobs.begin(),
                mobs.end(),
                [](const std::unique_ptr<Mob>& mob) { return !mob->getIsAlive(); }
            ),
            mobs.end()
        );
        if (selected_mob != nullptr) {
            const bool selected_still_exists = std::any_of(
                mobs.begin(),
                mobs.end(),
                [selected_mob](const std::unique_ptr<Mob>& mob) { return mob.get() == selected_mob; }
            );
            if (!selected_still_exists) {
                selected_mob = nullptr;
            }
        }

        // Начало отрисовки кадра.
        window.clear(sf::Color::White);

        // Отрисовка пола тайлами по всей карте.
        main_helpers::draw_tiled_floor(window, window_size);

        // Геометрия мира.
        for (const auto& wall : walls) {
            sf::RectangleShape wall_shape(wall.size);
            wall_shape.setPosition(wall.position);
            wall_shape.setFillColor(sf::Color(255, 255, 255));
            window.draw(wall_shape);
        }

        // Сущности и визуальный фидбек боя.
        window.draw(player->getSprite());
        for (const auto& mob : mobs) {
            window.draw(mob->getSprite());
        }
        if (selected_mob != nullptr && selected_mob->getIsAlive()) {
            const auto selected_bounds = selected_mob->getSprite().getGlobalBounds();
            sf::RectangleShape selection_outline(selected_bounds.size);
            selection_outline.setPosition(selected_bounds.position);
            selection_outline.setFillColor(sf::Color::Transparent);
            selection_outline.setOutlineThickness(2.0f);
            selection_outline.setOutlineColor(sf::Color::Yellow);
            window.draw(selection_outline);
        }
        for (const auto& damage_text : damage_texts) {
            if (textures::ui_font_loaded) {
                sf::Text damage_value_text(textures::ui_font);
                damage_value_text.setCharacterSize(20);
                damage_value_text.setFillColor(sf::Color::Red);
                damage_value_text.setString("-" + std::to_string(damage_text.value));
                damage_value_text.setPosition(damage_text.position);
                window.draw(damage_value_text);
            }
        }

        // HUD игрока.
        const float hp_ratio = (player->getMaxHealth() > 0.0f)
            ? (player->getHealth() / player->getMaxHealth())
            : 0.0f;

        sf::RectangleShape hp_background(sf::Vector2f(300.0f, 20.0f));
        hp_background.setPosition(sf::Vector2f(20.0f, 20.0f));
        hp_background.setFillColor(sf::Color(60, 60, 60));

        sf::RectangleShape hp_fill(sf::Vector2f(300.0f * hp_ratio, 20.0f));
        hp_fill.setPosition(sf::Vector2f(20.0f, 20.0f));
        hp_fill.setFillColor(sf::Color::Green);

        window.draw(hp_background);
        window.draw(hp_fill);

        // Оверлеи UI по состоянию (смерть имеет приоритет над паузой).
        if (is_dead) {
            sf::RectangleShape death_overlay(sf::Vector2f(
                static_cast<float>(window_size.x),
                static_cast<float>(window_size.y)
            ));
            death_overlay.setFillColor(sf::Color(0, 0, 0, 170));
            window.draw(death_overlay);

            window.draw(respawn_button);
            window.draw(death_exit_button);

            if (textures::ui_font_loaded) {
                const sf::Text death_text = main_helpers::make_ui_text(
                    "You Died",
                    52,
                    sf::Vector2f(screen_center.x - 110.0f, screen_center.y - 190.0f),
                    sf::Color::White
                );

                const sf::Text respawn_text = main_helpers::make_ui_text(
                    "Respawn",
                    36,
                    sf::Vector2f(respawn_button.getPosition().x + 78.0f, respawn_button.getPosition().y + 14.0f),
                    sf::Color::White
                );

                const sf::Text death_exit_text = main_helpers::make_ui_text(
                    "Exit",
                    36,
                    sf::Vector2f(death_exit_button.getPosition().x + 120.0f, death_exit_button.getPosition().y + 14.0f),
                    sf::Color::White
                );

                window.draw(death_text);
                window.draw(respawn_text);
                window.draw(death_exit_text);
            }
        } else if (is_paused) {
            sf::RectangleShape pause_overlay(sf::Vector2f(
                static_cast<float>(window_size.x),
                static_cast<float>(window_size.y)
            ));
            pause_overlay.setFillColor(sf::Color(0, 0, 0, 140));
            window.draw(pause_overlay);

            window.draw(continue_button);
            window.draw(exit_button);

            if (textures::ui_font_loaded) {
                const sf::Text continue_text = main_helpers::make_ui_text(
                    "Continue",
                    36,
                    sf::Vector2f(continue_button.getPosition().x + 72.0f, continue_button.getPosition().y + 14.0f),
                    sf::Color::White
                );

                const sf::Text exit_text = main_helpers::make_ui_text(
                    "Exit",
                    36,
                    sf::Vector2f(exit_button.getPosition().x + 120.0f, exit_button.getPosition().y + 14.0f),
                    sf::Color::White
                );

                window.draw(continue_text);
                window.draw(exit_text);
            }
        }

        window.display();
    }

    // Ручная очистка, так как player хранится в raw pointer.
    delete player;
}