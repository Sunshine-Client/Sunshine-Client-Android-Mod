#pragma once

#include <sunshineclient/events/Event.hpp>

namespace sunshineclient::sdk { class Player; }

namespace sunshineclient::events {

struct LocalPlayerPreTickEvent {
    static constexpr EventType type = EventType::LocalPlayerPreTick;
    sdk::Player* player;
};

}
