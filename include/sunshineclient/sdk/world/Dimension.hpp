#pragma once

#include <sunshineclient/sdk/Memory.hpp>
#include <sunshineclient/sdk/Offsets.hpp>
#include <sunshineclient/sdk/world/BlockSource.hpp>
#include <sunshineclient/sdk/world/Weather.hpp>

namespace sunshineclient::sdk {

class Dimension {
public:
    BlockSource* blockSource() { return field<BlockSource*>(this, offsets::Dimension::mBlockSource); }
    Weather* weather() { return field<Weather*>(this, offsets::Dimension::mWeather); }
};

}
