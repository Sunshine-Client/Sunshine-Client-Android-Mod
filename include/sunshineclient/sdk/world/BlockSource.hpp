#pragma once

#include <sunshineclient/sdk/Functions.hpp>
#include <sunshineclient/sdk/Memory.hpp>
#include <sunshineclient/sdk/Offsets.hpp>
#include <sunshineclient/sdk/Types.hpp>

namespace sunshineclient::sdk {

class LevelChunk;

class BlockSource {
public:
    int dimensionId() {
        const auto target = function<int (*)(BlockSource*)>(memory::SignatureId::BlockSourceGetDimensionId);
        return target ? target(this) : -1;
    }

    int minHeight() const { return field<std::int16_t>(this, offsets::BlockSource::mMinHeight); }
    int maxHeight() const { return field<std::int16_t>(this, offsets::BlockSource::mMaxHeight); }

    LevelChunk* chunk(const ChunkPos& position) {
        const auto target = function<LevelChunk* (*)(BlockSource*, const ChunkPos&)>(memory::SignatureId::BlockSourceGetChunk);
        return target ? target(this, position) : nullptr;
    }
};

}
