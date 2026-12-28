#include "autosprint.hpp"
#include <sunshineclient/events/EventBus.hpp>
#include <sunshineclient/sdk/input/MoveInput.hpp>

AutoSprintModule::AutoSprintModule()
    : Module("AutoSprint", "Holds Minecraft's native sprint input for you.") {}

void AutoSprintModule::onInit() {
    sunshineclient::events::bus().subscribe<sunshineclient::events::LocalPlayerPreTickEvent>([this](auto& event) {
        if (!enabled || !event.player) return;
        auto* input = sunshineclient::sdk::moveInputComponent(event.player);
        if (!input) return;
        input->mRawInputState.set(MoveInputState::Flag::SprintDown, true);
    }, sunshineclient::events::EventPriority::First);
}
