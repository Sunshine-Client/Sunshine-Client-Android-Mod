#pragma once

#include <sunshineclient/Api.hpp>
#include <sunshineclient/memory/Signatures.hpp>
#include <sunshineclient/sdk/Functions.hpp>
#include <sunshineclient/sdk/Memory.hpp>
#include <sunshineclient/sdk/Offsets.hpp>
#include <sunshineclient/sdk/render/LevelRenderer.hpp>
#include <sunshineclient/sdk/world/Actor.hpp>
#include <sunshineclient/sdk/world/BlockSource.hpp>

namespace sunshineclient::sdk {

class ClientInstance {
public:
    static ClientInstance* current() {
        const auto* runtime = api::find();
        return api::compatible(runtime) && runtime->clientInstance ? runtime->clientInstance() : nullptr;
    }

    BlockSource* region() { const auto target = function<BlockSource* (*)(ClientInstance*)>(memory::SignatureId::ClientInstanceGetRegion); return target ? target(this) : nullptr; }
    void* minecraftGame() { const auto target = function<void* (*)(ClientInstance*)>(memory::SignatureId::ClientInstanceGetMinecraftGame); return target ? target(this) : nullptr; }
    LevelRenderer* levelRenderer() { return field<LevelRenderer*>(this, offsets::ClientInstance::mLevelRenderer); }

    Player* localPlayer(const api::ApiV1* runtime = nullptr) {
        using Function = Player*(*)(ClientInstance*);
        auto target = function<Function>(memory::SignatureId::ClientInstanceGetLocalPlayer, runtime);
        return target ? target(this) : nullptr;
    }

    void* packetSender(const api::ApiV1* runtime = nullptr) {
        using Function = void*(*)(ClientInstance*);
        auto target = function<Function>(memory::SignatureId::ClientInstanceGetPacketSender, runtime);
        return target ? target(this) : nullptr;
    }
};

}
