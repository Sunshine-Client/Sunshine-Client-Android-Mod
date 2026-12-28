#include <sunshineclient/Api.hpp>
#include <sunshineclient/events/EventBus.hpp>
#include <sunshineclient/memory/Signatures.hpp>
#include "GameHooks.hpp"

namespace {
std::uintptr_t resolveSignature(std::uint16_t id) {
    if (id >= static_cast<std::uint16_t>(sunshineclient::memory::SignatureId::Count)) return 0;
    return sunshineclient::memory::resolve(static_cast<sunshineclient::memory::SignatureId>(id));
}

sunshineclient::sdk::ClientInstance* clientInstance() {
    return reinterpret_cast<sunshineclient::sdk::ClientInstance*>(sunshineclient::core::gamehooks::clientInstance());
}

std::uint64_t subscribe(sunshineclient::events::EventType type, sunshineclient::events::EventPriority priority, sunshineclient::api::EventCallback callback, void* userData) {
    if (!callback) return 0;
    return sunshineclient::events::bus().subscribeRaw(type, [type, callback, userData](void* payload) { callback(type, payload, userData); }, priority);
}

void unsubscribe(std::uint64_t subscription) {
    sunshineclient::events::bus().unsubscribe(subscription);
}

const sunshineclient::api::ApiV1 api{
    sunshineclient::api::AbiVersion,
    sizeof(sunshineclient::api::ApiV1),
    resolveSignature,
    clientInstance,
    subscribe,
    unsubscribe
};
}

extern "C" SUNSHINECLIENT_API const sunshineclient::api::ApiV1* SunshineClient_GetApi(std::uint32_t version) {
    return version == sunshineclient::api::AbiVersion ? &api : nullptr;
}
