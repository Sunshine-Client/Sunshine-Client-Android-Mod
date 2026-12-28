#include "nofog.hpp"
#include <sunshineclient/memory/Signatures.hpp>
#include "core/memory/Hooks.hpp"
#include <sunshineclient/sdk/Memory.hpp>
#include <sunshineclient/sdk/Offsets.hpp>

static void (*_setupFogPlayer_orig)(void* _this, void* screenContext, float a3);
static NoFogModule* g_nofogMod = nullptr;

static void _setupFogPlayer_hook(void* _this, void* screenContext, float a3) {
    if (_setupFogPlayer_orig) {
        _setupFogPlayer_orig(_this, screenContext, a3);
    }

    if (g_nofogMod && g_nofogMod->enabled) {
        uintptr_t base = (uintptr_t)_this;

        
        float* mBaseFogStart = (float*)(base + sunshineclient::sdk::offsets::LevelRendererPlayer::mBaseFogStart);
        float* mBaseFogEnd   = (float*)(base + sunshineclient::sdk::offsets::LevelRendererPlayer::mBaseFogEnd);
        *mBaseFogStart = 999999.0f;
        *mBaseFogEnd   = 1000000.0f;

        
       uintptr_t camera_base = (uintptr_t)_this;
        float* mCurrentFogDensityMax = (float*)(camera_base + sunshineclient::sdk::offsets::LevelRendererPlayer::mCurrentFogDensityMax);
        *mCurrentFogDensityMax = 0.0f;
    }
}

NoFogModule::NoFogModule() : Module("NoFog", "Removes fog to improve visibility.") {
    m_patched = false;
    m_patchTarget = nullptr;
    g_nofogMod = this;
}

NoFogModule::~NoFogModule() {
    if (g_nofogMod == this) g_nofogMod = nullptr;
}

void NoFogModule::onInit() {
    if (m_patchTarget) return;
    uintptr_t addr = sunshineclient::memory::resolve(sunshineclient::memory::SignatureId::SetupFogPlayer); 
    if (addr != 0) {
        m_patchTarget = (void*)addr;
    }
}

void NoFogModule::applyPatch() {
    if (m_patched || !m_patchTarget) return;
    sunshineclient::hooks::install(m_patchTarget, (void*)_setupFogPlayer_hook, (void**)&_setupFogPlayer_orig);
    m_patched = true;
}

void NoFogModule::onEnable() {
    applyPatch();
}

void NoFogModule::onDisable() {
}
