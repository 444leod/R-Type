#ifndef LIB_PREMADE_MODULES_RENDERING_IEVENTAWARESCENE_HPP_
#define LIB_PREMADE_MODULES_RENDERING_IEVENTAWARESCENE_HPP_

#include <ECS/Registry.hpp>

template <typename EventType>
class IEventAwareScene {
  public:
    IEventAwareScene() = default;
    IEventAwareScene(const IEventAwareScene&) = delete;
    IEventAwareScene& operator=(const IEventAwareScene&) = delete;
    IEventAwareScene(IEventAwareScene&&) = delete;
    IEventAwareScene& operator=(IEventAwareScene&&) = delete;

    virtual ~IEventAwareScene() = default;

    virtual void trigger(const EventType& event, ecs::Registry& registry) = 0;
};

#endif // LIB_PREMADE_MODULES_RENDERING_IEVENTAWARESCENE_HPP_