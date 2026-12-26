#pragma once
#include "../src/BotClient.h"
#include "../src/EventModule.h"
#include <dpp/dpp.h>
#include <string>
#include "sqlite3.h"
#include "AuditLogEvents.h"
#include "GeminiClient.h"
#include "KnowledgeCache.h"
#include "scamDetect/NewMsgScamDetection.h"
#include "DB.h"
#include "ClickHandler.h"
#include "GameLogHelper.h"
#include "scamDetect/EditMsgScamDetection.h"

enum class LogType
{
    Info,
    Warning,
    Alert,
    Success
};

enum class ObjectType
{
    Channel,
    Member,
    Role,
    Emoji

};

class ModLogModule : public EventModule {
    private:
    BotClient& bot;
    sqlite3* sqlite;
    GeminiClient& gemini;
    KnowledgeCache& knowledgeCache;
    NewMsgScamDetection& newMsgScamDetect;
    EditMsgScamDetection& editMsgScamDetect;
    DB db;
    ClickHandler clickHandler;
    GameLogHelper gameLogHelper;









    void sendLogWithAudit(const dpp::snowflake guild_id, AuditLogEvent action_type, const dpp::snowflake& object_id,
                       std::string title, ObjectType eventObject, LogType logType,
                       std::string precomputed_display = "");

    void sendLog(dpp::snowflake guild_id, LogType type, const std::string& title, const std::string& description);


    void onButtonClick(const dpp::button_click_t& event)
    {
        clickHandler.onButtonClick(event);
    };
    void onSelectClick(const dpp::select_click_t& event)
    {
        clickHandler.onSelectClick(event);
    };

    void onMemberJoin(const dpp::guild_member_add_t& event);
    void onMemberBan(const dpp::guild_ban_add_t& event);
    void onMemberUnban(const dpp::guild_ban_remove_t& event);
    void onRoleCreate(const dpp::guild_role_create_t& event);
    void onRoleDelete(const dpp::guild_role_delete_t& event);
    //todo role update
    void onChannelCreate(const dpp::channel_create_t& event);
    void onChannelDelete(const dpp::channel_delete_t& event);
    void onChannelUpdate(const dpp::channel_update_t& event);
    void onMemberRemove(const dpp::guild_member_remove_t& event);
    void onInviteCreate(const dpp::invite_create_t& event);
    void onInviteDelete(const dpp::invite_delete_t& event);
    void onGuildEmojisUpdate(const dpp::guild_emojis_update_t& event);
    void onMessageDelete(const dpp::message_delete_t& event);
    void onMessageCreate(const dpp::message_create_t& event);
    void onMessageBulkDelete(const dpp::message_delete_bulk_t& event);
    void onMessageEdit(const dpp::message_update_t& event);

    void onThreadCreate(const dpp::thread_create_t& event);

    void onNicknameUpdate(const dpp::user_update_t& event);

    std::unordered_map<dpp::snowflake, std::map<dpp::snowflake, dpp::emoji>> emoji_cache;
    std::unordered_map<dpp::snowflake, std::pair<dpp::snowflake, std::string>> message_cache;

    public:

    ModLogModule(BotClient& bot_ref, sqlite3* sqlite_ref, GeminiClient& gemini_ref, KnowledgeCache& knowledgeCache_ref,NewMsgScamDetection& scamMessageScan_ref,EditMsgScamDetection& editMsgScamDetect_ref)
        : bot(bot_ref), sqlite(sqlite_ref), gemini(gemini_ref), knowledgeCache(knowledgeCache_ref),
          newMsgScamDetect(scamMessageScan_ref), editMsgScamDetect(editMsgScamDetect_ref), db(sqlite_ref),
          clickHandler(bot_ref), gameLogHelper(bot_ref) {
    }


    void registerHandlers() override;

};