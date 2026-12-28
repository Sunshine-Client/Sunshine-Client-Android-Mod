#pragma once

#include <sunshineclient/events/Event.hpp>

namespace sunshineclient::events {

struct FrameEvent {
    static constexpr EventType type = EventType::Frame;
};

}
