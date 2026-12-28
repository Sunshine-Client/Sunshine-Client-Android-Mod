#include "SunshineTag.hpp"
#include "core/memory/Hooks.hpp"
#include <sunshineclient/memory/Signatures.hpp>
#include <string>

static SunshineTagModule* g_sunshineTagMod = nullptr;
std::mutex SunshineTagModule::s_mutex;
std::unordered_set<std::string> SunshineTagModule::s_sunshineUsers;

using DrawTextFn = void (*)(void*, void*, const void*, std::string&&, const void*,
                            float, std::uint8_t, const void*, const void*);
static DrawTextFn drawTextOriginal = nullptr;

void SunshineTagModule::setOnlineUsers(const std::unordered_set<std::string>& users) {
    std::lock_guard<std::mutex> lock(s_mutex);
    s_sunshineUsers = users;
}

bool SunshineTagModule::isSunshineUser(const std::string& username) {
    std::lock_guard<std::mutex> lock(s_mutex);
    return s_sunshineUsers.find(username) != s_sunshineUsers.end();
}

static void applySunshineTag(std::string& text) {
    if (!g_sunshineTagMod || !g_sunshineTagMod->enabled) return;
    if (text.find("[Sunshine]") != std::string::npos) return;

    std::lock_guard<std::mutex> lock(SunshineTagModule::s_mutex);
    for (const auto& user : SunshineTagModule::s_sunshineUsers) {
        if (user.empty()) continue;
        std::size_t pos = text.find(user);
        if (pos != std::string::npos) {
            text.insert(pos, "\xC2\xA7" "g[Sunshine] \xC2\xA7" "r");
            break;
        }
    }
}

static void drawTextHook(void* context, void* font, const void* rect, std::string&& text,
                         const void* color, float alpha, std::uint8_t alignment,
                         const void* measure, const void* caret) {
    applySunshineTag(text);
    if (drawTextOriginal) {
        drawTextOriginal(context, font, rect, std::move(text), color, alpha, alignment, measure, caret);
    }
}

SunshineTagModule::SunshineTagModule()
    : Module("SunshineTag", "Displays [Sunshine] next to Sunshine Client users.") {
    g_sunshineTagMod = this;
}

SunshineTagModule::~SunshineTagModule() {
    if (g_sunshineTagMod == this) g_sunshineTagMod = nullptr;
}

void SunshineTagModule::onInit() {
    using sunshineclient::memory::SignatureId;
    using sunshineclient::memory::resolve;
    if (!drawTextOriginal) {
        const auto target = resolve(SignatureId::MinecraftUIRenderContextDrawText);
        if (target) {
            sunshineclient::hooks::install(reinterpret_cast<void*>(target),
                                        reinterpret_cast<void*>(drawTextHook),
                                        reinterpret_cast<void**>(&drawTextOriginal),
                                        pl::memory::HookPriority::Low);
        }
    }
}

void SunshineTagModule::onEnable() {}
void SunshineTagModule::onDisable() {}