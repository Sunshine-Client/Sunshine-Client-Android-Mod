#pragma once

#include "../Module.hpp"
#include <mutex>
#include <string>
#include <unordered_set>

class SunshineTagModule : public Module {
public:
    SunshineTagModule();
    ~SunshineTagModule() override;

    void onInit() override;
    void onEnable() override;
    void onDisable() override;

    static void setOnlineUsers(const std::unordered_set<std::string>& users);
    static bool isSunshineUser(const std::string& username);

    static std::mutex s_mutex;
    static std::unordered_set<std::string> s_sunshineUsers;
};
