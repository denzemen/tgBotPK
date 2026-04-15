#pragma once
#include <tgbot/tgbot.h>
#include <vector>
TgBot::ReplyKeyboardMarkup::Ptr Button_Add(
    const std::vector<std::string>& newButton);

TgBot::ReplyKeyboardMarkup::Ptr Button_Add_Down(
    const std::vector<std::string>& newButton);

TgBot::InlineKeyboardMarkup::Ptr InlineButton_Add(
    const std::vector<std::string>& vector);

template <typename T>
TgBot::InlineKeyboardMarkup::Ptr InlineButton_Add_Role(
    const std::unordered_map<int, T>& map
) {
    TgBot::InlineKeyboardMarkup::Ptr keyboard(new TgBot::InlineKeyboardMarkup);

    for (const auto& item : map) {  // <-- здесь один for
        auto btn = std::make_shared<TgBot::InlineKeyboardButton>();
        btn->text = item.second.get_name();
        btn->callbackData = std::to_string(item.first);
        
        keyboard->inlineKeyboard.push_back({btn});
    }
    return keyboard;
}

    
std::vector<std::string> button1={"/start"};
std::vector<std::string> button2={"Учитель","Ученик"};
std::vector<std::string> button3={"Мое расписание","Мое расписание сегодня","Назад"};
std::vector<std::string> button4={"Назад"}; 
std::vector<std::string> button5={"Понедельник","Вторник","Среда","Четверг","Пятница","Суббота","Воскресенье"};