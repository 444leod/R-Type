/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** DrawTextsSystem
*/

#ifndef DRAW_TEXTS_SYSTEM_HPP_
#define DRAW_TEXTS_SYSTEM_HPP_

#include "PremadeSystems/Abstracts/ARenderSystem.hpp"

#include "PremadeModules/Rendering/ResourcesManager.hpp"

#include "PremadeComponents/Displayable/Text.hpp"
#include "PremadeComponents/Transform.hpp"

#include <SFML/Graphics.hpp>
#include <map>

class DrawTextsSystem final : public ARenderSystem
{
  public:
    explicit DrawTextsSystem(ResourcesManager& resourceManager) : ARenderSystem("DrawTextsSystem"), _fonts(resourceManager.fonts()) {}

    void execute(ecs::Registry& registry, sf::RenderWindow& window) override
    {
        registry.view<Transform, Text>().each(
            [&](const auto&, auto& transform, auto& text)
            {
                if (!this->_fonts.contains(text.font))
                {
                    auto font = sf::Font{};
                    if (!font.openFromFile(text.font))
                        std::cerr << "Failed to load font: " << text.font << std::endl;
                    this->_fonts[text.font] = font;
                    return;
                }
                sf::Text textObj(this->_fonts.at(text.font), text.message, text.fontSize);
                textObj.setPosition(sf::Vector2f(transform.x, transform.y));
                textObj.setFillColor(sf::Color(text.color.r, text.color.g, text.color.b, text.color.a));
                window.draw(textObj);
            });
    }

  private:
    std::map<std::string, sf::Font>& _fonts;
};

#endif /* !DRAW_TEXTS_SYSTEM_HPP_ */
