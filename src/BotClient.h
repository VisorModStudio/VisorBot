#pragma once
#include <dpp/dpp.h>
#include <sqlite3.h>
#include "../services/KnowledgeCache.h"
#include <memory>


struct DatabaseDeleter {

    void operator() (sqlite3 *db) const noexcept {

        sqlite3_close(db);
    }

};

using DatabasePtr = std::unique_ptr<sqlite3, DatabaseDeleter>;

class BotClient : public dpp::cluster
{
public:
    BotClient();
    
    sqlite3* getDB() const { return db.get(); }
    KnowledgeCache knowledgeCache;

    bool userHasAdminPermission(dpp::snowflake user_id);
    void addColumnIfNotExists(const std::string& table, const std::string& column, const std::string& type);



private:
    DatabasePtr db;
    void InitDatabase();
};



