#include "DB.h"
#include "SqliteStatement.h"

dpp::snowflake DB::getColumnFromServerConfig(dpp::snowflake guild_id, std::string column) const
{
    dpp::snowflake channel_id = 0;


    std::string sql = "SELECT " + column + " FROM ServerConfig WHERE GuildID = ?;";
    sqlite3_stmt* raw_stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK)
    {
        return channel_id;
    }

    StatementPtr stmt{raw_stmt};

    sqlite3_bind_int64(stmt.get(), 1, static_cast<int64_t>(guild_id));

    if (sqlite3_step(stmt.get()) == SQLITE_ROW)
    {
        channel_id = static_cast<dpp::snowflake>(sqlite3_column_int64(stmt.get(), 0));
    }

    return channel_id;
}

std::string DB::getStringColumnFromServerConfig(dpp::snowflake guild_id, std::string column) const
{
    std::string result = "";

    std::string sql = "SELECT " + column + " FROM ServerConfig WHERE GuildID = ?;";
    sqlite3_stmt* raw_stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK)
    {
        return result;
    }

    StatementPtr stmt{raw_stmt};

    sqlite3_bind_int64(stmt.get(), 1, static_cast<int64_t>(guild_id));

    if (sqlite3_step(stmt.get()) == SQLITE_ROW)
    {
        const unsigned char* text = sqlite3_column_text(stmt.get(), 0);

        if (text != nullptr) {
            result = reinterpret_cast<const char*>(text);
        }
    }

    return result;
}

std::vector<dpp::snowflake> DB::getPatreonRoles(dpp::snowflake guild_id) const
{
    std::vector<dpp::snowflake> roles;
    std::string sql = "SELECT RoleID FROM PatreonRoles WHERE GuildID = ?;";
    sqlite3_stmt* raw_stmt = nullptr;


    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK)
    {
        return roles;
    }

    StatementPtr stmt{raw_stmt};

    std::string guild_id_str = std::to_string(guild_id);
    sqlite3_bind_text(stmt.get(), 1, guild_id_str.c_str(), -1, SQLITE_STATIC);

    while (sqlite3_step(stmt.get()) == SQLITE_ROW)
    {
        const unsigned char* text = sqlite3_column_text(stmt.get(), 0);
        if (text != nullptr)
        {
            roles.emplace_back(std::stoull(reinterpret_cast<const char*>(text)));
        }
    }

    return roles;
}

bool DB::hasPastPatreonSub(dpp::snowflake guild_id, dpp::snowflake user_id) const
{
    bool result = false;
    std::string sql = "SELECT 1 FROM PastPatreonSubs WHERE GuildID = ? AND UserID = ? LIMIT 1;";
    sqlite3_stmt* raw_stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK)
    {
        return result;
    }

    StatementPtr stmt{raw_stmt};

    std::string guild_id_str = std::to_string(guild_id);
    std::string user_id_str = std::to_string(user_id);
    sqlite3_bind_text(stmt.get(), 1, guild_id_str.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt.get(), 2, user_id_str.c_str(), -1, SQLITE_STATIC);
    result = sqlite3_step(stmt.get()) == SQLITE_ROW;

    return result;
}

bool DB::addPastPatreonSub(dpp::snowflake guild_id, dpp::snowflake user_id) const
{
    std::string sql = "INSERT OR IGNORE INTO PastPatreonSubs (GuildID, UserID) VALUES (?, ?);";
    sqlite3_stmt* raw_stmt = nullptr;
    bool result = false;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK)
    {
        return result;
    }

    StatementPtr stmt{raw_stmt};

    std::string guild_id_str = std::to_string(guild_id);
    std::string user_id_str = std::to_string(user_id);
    sqlite3_bind_text(stmt.get(), 1, guild_id_str.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt.get(), 2, user_id_str.c_str(), -1, SQLITE_STATIC);
    result = sqlite3_step(stmt.get()) == SQLITE_DONE;

    return result;
}

