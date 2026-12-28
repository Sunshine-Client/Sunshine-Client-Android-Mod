#pragma once

#include <sunshineclient/events/Event.hpp>

namespace sunshineclient::sdk { class ClientInstance; }

namespace sunshineclient::events {

struct ClientInstanceUpdateEvent {
    static constexpr EventType type = EventType::ClientInstanceUpdate;
    sdk::ClientInstance* clientInstance;
};

}
