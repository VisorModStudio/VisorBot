#pragma once
#include "../EventModule.h"
#include "DB.h"
#include <unordered_map>
#include <vector>

class PatreonMessager : public EventModule
{
    private:
    BotClient& bot;
    DB db;
    std::unordered_map<dpp::snowflake, std::unordered_map<dpp::snowflake, std::vector<dpp::snowflake>>> member_roles;

    void onMemberUpdate(const dpp::guild_member_update_t& event);

    public:
    PatreonMessager(BotClient& bot_ref, sqlite3* db_ref) : bot(bot_ref), db(db_ref) {}

    void registerHandlers() override;
};
