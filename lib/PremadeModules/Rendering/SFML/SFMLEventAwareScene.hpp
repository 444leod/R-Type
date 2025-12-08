#ifndef SFML_EVENT_AWARE_SCENE_HPP_
#define SFML_EVENT_AWARE_SCENE_HPP_

#include <SFML/Window/Event.hpp>

#include "PremadeModules/Rendering/IEventAwareScene.hpp"

class SFMLEventAwareScene : public IEventAwareScene<sf::Event> {
  public:
    SFMLEventAwareScene() = default;
    SFMLEventAwareScene(const SFMLEventAwareScene&) = delete;
    SFMLEventAwareScene& operator=(const SFMLEventAwareScene&) = delete;
    SFMLEventAwareScene(SFMLEventAwareScene&&) = delete;
    SFMLEventAwareScene& operator=(SFMLEventAwareScene&&) = delete;

    ~SFMLEventAwareScene() override = default;
};

#endif /* !SFML_EVENT_AWARE_SCENE_HPP_ */