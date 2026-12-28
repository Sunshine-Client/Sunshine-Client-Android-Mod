#pragma once

#include <sunshineclient/sdk/Memory.hpp>
#include <sunshineclient/sdk/Offsets.hpp>
#include <sunshineclient/sdk/Types.hpp>

namespace sunshineclient::sdk {

class HitResult {
public:
    int type() const { return field<int>(this, offsets::HitResult::mType); }
    const Vec3& startPosition() const { return field<Vec3>(this, offsets::HitResult::mStartPos); }
    const Vec3& position() const { return field<Vec3>(this, offsets::HitResult::mPos); }
};

}
