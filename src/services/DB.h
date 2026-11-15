#pragma once
#include "dpp/dpp.h"
#include "sqlite3.h"
#include <vector>

class DB
{
    private:

    sqlite3* db;

    public:

    explicit DB(sqlite3* handle) : db(handle) {}

    dpp::snowflake getColumnFromServerConfig(dpp::snowflake guild_id, std::string column) const;
    std::string getStringColumnFromServerConfig(dpp::snowflake guild_id, std::string column) const;
    std::vector<dpp::snowflake> getPatreonRoles(dpp::snowflake guild_id) const;
    bool hasPastPatreonSub(dpp::snowflake guild_id, dpp::snowflake user_id) const;
    bool addPastPatreonSub(dpp::snowflake guild_id, dpp::snowflake user_id) const;

};
