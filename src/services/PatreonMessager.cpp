#include "PatreonMessager.h"
#include <algorithm>

void PatreonMessager::registerHandlers()
{
    bot.on_guild_member_update([this](const dpp::guild_member_update_t& event)
    {
        onMemberUpdate(event);
    });
}

void PatreonMessager::onMemberUpdate(const dpp::guild_member_update_t& event)
{
    dpp::snowflake guild_id = event.updating_guild.id;
    dpp::snowflake user_id = event.updated.user_id;
    const std::vector<dpp::snowflake>& current_roles = event.updated.get_roles();

    auto& guild_members = member_roles[guild_id];
    auto previous_member = guild_members.find(user_id);
    std::vector<dpp::snowflake> previous_roles;

    if (previous_member != guild_members.end())
    {
        previous_roles = previous_member->second;
    }

    guild_members[user_id] = current_roles;

    std::vector<dpp::snowflake> patreon_roles = db.getPatreonRoles(guild_id);
    bool got_patreon_role = false;

    for (const auto& role_id : patreon_roles)
    {
        bool has_role = std::find(current_roles.begin(), current_roles.end(), role_id) != current_roles.end();
        bool had_role = std::find(previous_roles.begin(), previous_roles.end(), role_id) != previous_roles.end();

        if (has_role && !had_role)
        {
            got_patreon_role = true;
            break;
        }
    }

    if (!got_patreon_role) return;

    bool was_patreon = db.hasPastPatreonSub(guild_id, user_id);
    dpp::snowflake channel_id = db.getColumnFromServerConfig(guild_id, "PatreonWelcomeChannelID");
    std::string message_text = was_patreon
        ? db.getStringColumnFromServerConfig(guild_id, "PatreonResubMessage")
        : db.getStringColumnFromServerConfig(guild_id, "PatreonWelcomeMessage");

    if (message_text.empty())
    {
        message_text = was_patreon
            ? "Thank you for resubscribing to Patreon, <@" + user_id.str() + ">!"
            : "Welcome to the Patreon supporters, <@" + user_id.str() + ">! Thank you for supporting us!";
    }

    if (channel_id != 0)
    {
        dpp::message message(channel_id, "<@" + user_id.str() + ">\n" + message_text);
        message.set_allowed_mentions(false, false, false, false, {user_id}, {});
        bot.message_create(message);
    }

    db.addPastPatreonSub(guild_id, user_id);
}
