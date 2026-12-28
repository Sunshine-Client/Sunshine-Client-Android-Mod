#include "quickloot.hpp"

#include <sunshineclient/events/EventBus.hpp>
#include <sunshineclient/memory/Signatures.hpp>
#include <limits>

QuickLootModule::QuickLootModule()
    : Module("Quick Loot", "Moves tapped item stacks from a container into your inventory.") {}

void QuickLootModule::onInit() {
    m_handleAutoPlace = reinterpret_cast<HandleAutoPlaceFn>(
        sunshineclient::memory::resolve(sunshineclient::memory::SignatureId::ContainerScreenControllerHandleAutoPlace)
    );

    sunshineclient::events::bus().subscribe<sunshineclient::events::ContainerSlotSelectedEvent>(
        [this](auto& event) {
            if (event.afterSelection || !enabled || !m_handleAutoPlace || m_transferring || !event.controller ||
                event.index < 0 || event.collectionName != "container_items") return;
            m_transferring = true;
            struct TransferGuard {
                bool& active;
                ~TransferGuard() { active = false; }
            } guard{m_transferring};
            m_handleAutoPlace(event.controller, std::numeric_limits<int>::max(), event.collectionName, event.index);
            event.cancel();
        },
        sunshineclient::events::EventPriority::First
    );
}
