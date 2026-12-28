#pragma once

#include <sunshineclient/sdk/client/ClientInstance.hpp>
#include <chrono>

namespace sunshineclient::core::terrain {

struct Build {
    sdk::RenderChunkBuilder* builder;
    const sdk::RenderChunkGeometry* geometry;
};

bool install();
const Build* current();
void requestRebuild(std::chrono::milliseconds delay = {});
void flushRebuild(sdk::ClientInstance* client);

}
