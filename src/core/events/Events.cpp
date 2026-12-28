#include <sunshineclient/events/EventBus.hpp>

namespace sunshineclient::events {

EventBus& bus() {
    static EventBus instance;
    return instance;
}

}
