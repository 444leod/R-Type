#ifndef SFML_RENDERING_SCENE_HPP_
#define SFML_RENDERING_SCENE_HPP_

#include <SFML/Graphics/Font.hpp>

#include "PremadeModules/Rendering/IRenderingScene.hpp"

class SFMLRenderingScene : public IRenderingScene<sf::RenderWindow, sf::Font, sf::Texture> {

  public:
    using Request = RenderRequest<sf::RenderWindow, sf::Font, sf::Texture>;
    SFMLRenderingScene() = default;
    SFMLRenderingScene(const SFMLRenderingScene&) = delete;
    SFMLRenderingScene& operator=(const SFMLRenderingScene&) = delete;
    SFMLRenderingScene(SFMLRenderingScene&&) = delete;
    SFMLRenderingScene& operator=(SFMLRenderingScene&&) = delete;

    ~SFMLRenderingScene() override = default;
};

#endif