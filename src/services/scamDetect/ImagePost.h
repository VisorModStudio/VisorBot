#pragma once
#include <dpp/snowflake.h>

struct ImagePost {
    dpp::snowflake msgID;
    dpp::snowflake channelID;
    int imageCount;
    time_t timestamp;
};
