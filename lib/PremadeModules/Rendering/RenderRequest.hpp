#ifndef R_TYPE_RENDERREQUEST_HPP
#define R_TYPE_RENDERREQUEST_HPP

#include <cstdint>

#include "PremadeModules/Rendering/AResourcesManager.hpp"

#include "PremadeComponents/WorldTransform.hpp"

template <typename TargetType, typename FontType, typename TextureType>
struct RenderRequest {
    std::uint64_t sortKey = 0;
    const WorldTransform* worldTransform = nullptr;
    const void* data = nullptr;

    using RenderFn = void (*)(
        const void* data,
        TargetType& target,
        const WorldTransform* worldTransform,
        AResourcesManager<FontType, TextureType>& resourcesManager
    );
    RenderFn renderFn = nullptr;
};

#endif // R_TYPE_RENDERREQUEST_HPP