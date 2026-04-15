#pragma once
#include <tgbot/tgbot.h>
#include "struct.h"
#include "keyboard.h"

void runBot(const TgBot::Bot& bot);
void handleStart(TgBot::Message::Ptr message, user& user);
void handleSelectRole(TgBot::Message::Ptr message, user& user);
void handleInline(TgBot::Message::Ptr message, user& user);
void handleCallback(TgBot::CallbackQuery::Ptr query, user& user);