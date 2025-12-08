#ifndef LIB_PREMADE_MODULES_RENDERING_IRENDERINGSCENE_HPP_
#define LIB_PREMADE_MODULES_RENDERING_IRENDERINGSCENE_HPP_

#include <ECS/Registry.hpp>

#include "PremadeModules/Rendering/AResourcesManager.hpp"
#include "PremadeModules/Rendering/RenderQueue.hpp"

#include "RenderRequest.hpp"

template <typename TargetType, typename FontType, typename TextureType>
class IRenderingScene {

  public:
    using ResourcesManagerType = AResourcesManager<FontType, TextureType>;
    using Request = RenderRequest<TargetType, FontType, TextureType>;

    IRenderingScene() = default;
    IRenderingScene(const IRenderingScene&) = delete;
    IRenderingScene& operator=(const IRenderingScene&) = delete;
    IRenderingScene(IRenderingScene&&) = delete;
    IRenderingScene& operator=(IRenderingScene&&) = delete;

    virtual ~IRenderingScene() = default;

    virtual void render(ecs::Registry& registry, RenderQueue<Request>& requests) = 0;
    virtual void loadResources(std::unique_ptr<ResourcesManagerType>& resourcesManager) = 0;
};

#endif // LIB_PREMADE_MODULES_RENDERING_IRENDERINGSCENE_HPP_