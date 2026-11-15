#include "SetPatreonMessage.h"
#include "../src/BotClient.h"
#include <sqlite3.h>
#include <string>
#include <dpp/dpp.h>

std::string SetPatreonMessage::getName() const
{
    return "setpatreonmessage";
}

std::string SetPatreonMessage::getDescription() const
{
    return "Sets the Patreon welcome messages";
}

void SetPatreonMessage::execute(const dpp::slashcommand_t& event)
{
    std::string GuildID = std::to_string(event.command.guild_id);
    std::string message_type = std::get<std::string>(event.get_parameter("message_type"));
    std::string message_value = std::get<std::string>(event.get_parameter("message"));
    std::string targetColumn = "";

    if (message_type == "First_Time") targetColumn = "PatreonWelcomeMessage";
    else if (message_type == "Resubscribe") targetColumn = "PatreonResubMessage";

    if (targetColumn.empty() || message_value.empty()) {
        event.reply(dpp::message("Please provide a message!").set_flags(dpp::m_ephemeral));
        return;
    }

    BotClient& client = static_cast<BotClient&>(bot);
    sqlite3* db = client.getDB();

    std::string query = "INSERT INTO ServerConfig (GuildID, " + targetColumn + ") VALUES (?, ?) "
                        "ON CONFLICT(GuildID) DO UPDATE SET " + targetColumn + " = excluded." + targetColumn + ";";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, GuildID.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, message_value.c_str(), -1, SQLITE_STATIC);

        if (sqlite3_step(stmt) == SQLITE_DONE) {
            event.reply(dpp::message(message_type + " message was successfully set").set_flags(dpp::m_ephemeral));
        } else {
            event.reply(dpp::message("Error while saving in DB").set_flags(dpp::m_ephemeral));
        }
    }
    else
    {
        event.reply(dpp::message("Internal DB error").set_flags(dpp::m_ephemeral));
    }

    sqlite3_finalize(stmt);
}
