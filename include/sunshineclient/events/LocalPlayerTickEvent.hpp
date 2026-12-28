#pragma once

#include <sunshineclient/events/Event.hpp>

namespace sunshineclient::sdk { class Player; }

namespace sunshineclient::events {

struct LocalPlayerTickEvent {
    static constexpr EventType type = EventType::LocalPlayerTick;
    sdk::Player* player;
};

}
