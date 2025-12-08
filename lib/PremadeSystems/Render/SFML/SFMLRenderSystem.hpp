#ifndef SFML_RENDER_SYSTEM_HPP
#define SFML_RENDER_SYSTEM_HPP

#include "PremadeSystems/Render/ARenderSystem.hpp"

class SFMLRenderSystem : public ARenderSystem<sf::RenderWindow, sf::Font, sf::Texture> {

  public:
    using Request = RenderRequest<sf::RenderWindow, sf::Font, sf::Texture>;
    explicit SFMLRenderSystem(const std::string& name) : ARenderSystem<sf::RenderWindow, sf::Font, sf::Texture>(name) {}
    SFMLRenderSystem(const SFMLRenderSystem&) = delete;
    SFMLRenderSystem& operator=(const SFMLRenderSystem&) = delete;
    SFMLRenderSystem(SFMLRenderSystem&&) = delete;
    SFMLRenderSystem& operator=(SFMLRenderSystem&&) = delete;
    ~SFMLRenderSystem() override = default;

  protected:
  private:
};

#endif