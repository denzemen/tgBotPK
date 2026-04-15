#include "keyboard.h"
TgBot::ReplyKeyboardMarkup::Ptr Button_Add(
    const std::vector<std::string>& newButton
    
){
    TgBot::ReplyKeyboardMarkup::Ptr keyboard(new TgBot::ReplyKeyboardMarkup);
    
    keyboard->resizeKeyboard = true;
    keyboard->oneTimeKeyboard = true;

    std::vector<TgBot::KeyboardButton::Ptr> row;

    for(auto&item:newButton){
        TgBot::KeyboardButton::Ptr button(new TgBot::KeyboardButton);
        button->text =item;

        row.push_back(button);
    }

    keyboard->keyboard.push_back(row);

    return keyboard;
}
TgBot::ReplyKeyboardMarkup::Ptr Button_Add_Down(
    const std::vector<std::string>& newButton
    
){
    TgBot::ReplyKeyboardMarkup::Ptr keyboard(new TgBot::ReplyKeyboardMarkup);
    
    keyboard->resizeKeyboard = true;
    keyboard->oneTimeKeyboard = true;


    for(auto&item:newButton){
        TgBot::KeyboardButton::Ptr button(new TgBot::KeyboardButton);
        button->text =item;

        keyboard->keyboard.push_back({button});
    }


    return keyboard;
}
TgBot::InlineKeyboardMarkup::Ptr InlineButton_Add(
    const std::vector<std::string>& vector
) {
    TgBot::InlineKeyboardMarkup::Ptr keyboard(new TgBot::InlineKeyboardMarkup);

    for (auto& item : vector) {
        auto btn = std::make_shared<TgBot::InlineKeyboardButton>();
        btn->text = item;
        btn->callbackData = item;
        
        keyboard->inlineKeyboard.push_back({btn});;
    }
    return keyboard;
}

