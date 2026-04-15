#include <iostream>
#include <unordered_map>
#include <tgbot/tgbot.h>
#include <string>
#include <vector>
#include "database.h"
#include "keyboard.h"
#include "struct.h"
#include "bot_brain.h"
#include <ctime>
using namespace std;
using namespace pqxx;
using namespace std::chrono;

void print_messege(const TgBot::Bot& bot,TgBot::Message::Ptr message,std::string NeededMassage){
    bot.getApi().sendMessage(message->chat->id, NeededMassage);
}

int main(int argc, char *argv[])
{
    DataBase(teachers_map,subjects_map,classes_map,vec_lesson);
    // РАБОТА С ТЕЛЕГРАМОМ

    TgBot::Bot bot("8490553047:AAEcikQmdCIWkeUZiKH6IgOTD3qGjxs-JZk");  
    runBot(bot);
}