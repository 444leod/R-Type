/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ARenderSystem
*/

#ifndef LIB_PREMADE_SYSTEMS_ABSTRACTS_ARENDERSYSTEM_HPP_
#define LIB_PREMADE_SYSTEMS_ABSTRACTS_ARENDERSYSTEM_HPP_

#include <Engine/Systems/ASystem.hpp>
#include <SFML/Graphics.hpp>

#include "PremadeModules/Rendering/AResourcesManager.hpp"
#include "PremadeModules/Rendering/RenderQueue.hpp"
#include "PremadeModules/Rendering/RenderRequest.hpp"

#include "PremadeComponents/WorldTransform.hpp"

// #include "PremadeModules/Rendering/ASceneRenderingModule.hpp"
// #include "PremadeModules/Rendering/GameRenderingModule.hpp"

template <typename TargetType, typename FontType, typename TextureType>
class ARenderSystem : public engine::ASystem {
    using Request = RenderRequest<TargetType, FontType, TextureType>;

  public:
    explicit ARenderSystem(const std::string& name) : ASystem(name) {}

    /**
     * @brief Execute a 'render' system's logic
     * @param window The window to render to
     */
    virtual void execute(ecs::Registry& registry, RenderQueue<Request>& requests) = 0;
};

#endif // LIB_PREMADE_SYSTEMS_ABSTRACTS_ARENDERSYSTEM_HPP_