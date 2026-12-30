#include "../BotClient.h"
#include <iostream>
#include <cstdlib>
#include <stdexcept>

BotClient::BotClient() : dpp::cluster(
    std::getenv("VISORBOT_TOKEN") ? std::getenv("VISORBOT_TOKEN") : "",
    dpp::i_default_intents | dpp::i_message_content | dpp::i_guild_members
)
{

    sqlite3* raw_db = nullptr;

    bool notOk = sqlite3_open("VisorBot.db", &raw_db) != SQLITE_OK;

    db.reset(raw_db);
    if (notOk)
    {
        throw std::runtime_error(
            db ? sqlite3_errmsg(db.get())
               : "Could not allocate database handle"
        );
    }

    std::cout << "Successfully opened database" << std::endl;
    InitDatabase();

}




void BotClient::InitDatabase()
{
    std::string sql = "CREATE TABLE IF NOT EXISTS ServerConfig ("
                      "GuildID TEXT PRIMARY KEY, "
                      "ModChannelID TEXT);"
                      "CREATE TABLE IF NOT EXISTS KnowledgeSources("
                      "SourceID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "GuildID TEXT NOT NULL,"
                      "SourceName TEXT NOT NULL,"
                      "Url TEXT NOT NULL);"
                      "CREATE TABLE IF NOT EXISTS PatreonRoles("
                      "GuildID TEXT NOT NULL,"
                      "RoleID TEXT NOT NULL,"
                      "PRIMARY KEY (GuildID, RoleID));"
                      "CREATE TABLE IF NOT EXISTS PastPatreonSubs("
                      "GuildID TEXT NOT NULL,"
                      "UserID TEXT NOT NULL,"
                      "PRIMARY KEY (GuildID, UserID));";

    char* errMsg = nullptr;
    if (sqlite3_exec(db.get(), sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

    addColumnIfNotExists("ServerConfig", "HelpChannelID", "TEXT");
    addColumnIfNotExists("ServerConfig", "IssueChannelID", "TEXT");
    addColumnIfNotExists("ServerConfig", "FaqChannelID", "TEXT");
    addColumnIfNotExists("ServerConfig", "IssueResponseChannelID", "TEXT");
    addColumnIfNotExists("ServerConfig", "PatreonWelcomeChannelID", "TEXT");
    addColumnIfNotExists("ServerConfig", "PatreonWelcomeMessage", "TEXT");
    addColumnIfNotExists("ServerConfig", "PatreonResubMessage", "TEXT");
}


void BotClient::addColumnIfNotExists(const std::string& table, const std::string& column, const std::string& type)
{
    std::string sql = "ALTER TABLE " + table + " ADD COLUMN " + column + " " + type + ";";
    char* errMsg = nullptr;

    if (sqlite3_exec(db.get(), sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK)
    {
        std::string err_str = errMsg ? errMsg : "";
        if (err_str.find("duplicate column name") == std::string::npos)
        {
            std::cerr << "SQL error (ALTER TABLE " << table << "." << column << "): " << errMsg << std::endl;
        }
        sqlite3_free(errMsg);
    }
}

bool BotClient::userHasAdminPermission(dpp::snowflake user_id)
{
    std::string user_str = std::to_string(user_id);
    std::string query = "SELECT HasPerms FROM UserHasAdmin WHERE UserID = ?";

    bool has_perms = false;


    return has_perms;
}
