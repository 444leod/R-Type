/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** ResourcesManager.hpp
*/

#ifndef SFML_RESOURCES_MANAGER_HPP
#define SFML_RESOURCES_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <map>

#include "PremadeModules/Rendering/AResourcesManager.hpp"

class SFMLResourcesManager final : public AResourcesManager<sf::Font, sf::Texture> {
  public:
    SFMLResourcesManager()
    {
        const std::map<const std::string, const std::string> defaultFonts = {
            {"arial", "assets/arial.ttf"},
        };

        for (const auto& [name, path] : defaultFonts) {
            this->loadFont(name, path);
        }
    }
    ~SFMLResourcesManager() override = default;
    SFMLResourcesManager(const SFMLResourcesManager&) = delete;
    SFMLResourcesManager& operator=(const SFMLResourcesManager&) = delete;
    SFMLResourcesManager(SFMLResourcesManager&&) = delete;
    SFMLResourcesManager& operator=(SFMLResourcesManager&&) = delete;

    sf::Texture& getTexture(const std::string& name) override
    {
        assert(this->_textures.contains(name) && "Texture not found in ResourcesManager");
        return this->_textures[name];
    }

    void loadTexture(const std::string& name, const std::string& path) override
    {
        if (this->_textures.contains(name)) {
            return;
        }
        sf::Texture texture;
        if (!texture.loadFromFile(path)) {
            throw std::runtime_error("Failed to load texture: " + path);
        }
        this->_textures[name] = std::move(texture);
    }

    sf::Font& getFont(const std::string& name) override
    {
        assert(this->_fonts.contains(name) && "Font not found in ResourcesManager");
        return this->_fonts[name];
    }

    void loadFont(const std::string& name, const std::string& path) override
    {
        if (this->_fonts.contains(name)) {
            return;
        }
        sf::Font font;
        if (!font.openFromFile(path)) {
            throw std::runtime_error("Failed to load font: " + path);
        }
        this->_fonts[name] = std::move(font);
    }

  private:
    std::unordered_map<std::string, sf::Texture> _textures;
    std::unordered_map<std::string, sf::Font> _fonts;
};

#endif // SFML_RESOURCES_MANAGER_HPP
