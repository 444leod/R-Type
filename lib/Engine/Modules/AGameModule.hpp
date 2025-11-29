/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** AGameModule
*/

#ifndef LIB_ENGINE_MODULES_AGAMEMODULE_HPP_
#define LIB_ENGINE_MODULES_AGAMEMODULE_HPP_

#include <ECS/Registry.hpp>

namespace engine {
    // Forward declaration
    class AScene;
    class RestrictedGame;

    class AGameModule {
      public:
        explicit AGameModule() = default;
        virtual ~AGameModule() = default;
        AGameModule(const AGameModule&) = delete;
        AGameModule& operator=(const AGameModule&) = delete;
        AGameModule(AGameModule&&) = delete;
        AGameModule& operator=(AGameModule&&) = delete;

        virtual void start(AScene& scene) = 0;
        virtual void refresh(AScene& scene) = 0;
        virtual void stop() = 0;
        virtual void update(ecs::Registry& registry) = 0;
    };
} // namespace engine

#endif // LIB_ENGINE_MODULES_AGAMEMODULE_HPP_