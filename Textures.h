#pragma once
#include <SFML/Graphics.hpp>

namespace textures {
    inline sf::Texture player_texture;
    inline sf::Texture mob_texture;
    inline sf::Texture floor_texture;
    inline sf::Font ui_font;
    inline bool ui_font_loaded = false;

    static void setTextures() {
        player_texture.loadFromFile("./Assets/voin.jpg");
        mob_texture.loadFromFile("./Assets/mob.png");
        floor_texture.loadFromFile("./Assets/floor.jpg");
        ui_font_loaded = ui_font.openFromFile("./Assets/arial.ttf");
    }
}
    