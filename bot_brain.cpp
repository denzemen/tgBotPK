#include "bot_brain.h"

void printSchedule(TgBot::Bot& bot,user& user,long long chat_id,int day,bool num){
    std::string schedule; std::vector<int> INDEX;
    if(user.ROLE==student) INDEX = search_classes_day(vec_lesson, user.ID,day,num);
            else if(user.ROLE==teacher) INDEX = search_teacher_day(vec_lesson, user.ID,day,num);
            for (auto &less : INDEX)
                {
                    schedule+=vec_lesson[less].get_schedule();//в строку schedule заносим все расписание на сегодня
                }
    if (schedule.empty()) schedule = "Занятий не найдено.";
    bot.getApi().sendMessage(chat_id, schedule);

}


void StartHandle(TgBot::Bot& bot,TgBot::Message::Ptr message,user& user,long long chat_id){//функция старта
        if(message->text=="/start"){
            bot.getApi().sendMessage(chat_id,"Добро пожаловать!");
            auto keyboard=Button_Add(buttonRole);
            bot.getApi().sendMessage(chat_id,"Выберите свою роль!",nullptr,0,keyboard);//выводим кнопки пользователю с выбором роли
            user.user_status=SELECT_ROLE;
        }
        else if(message->text!="/start"){
            bot.getApi().sendMessage(chat_id,"Напишите /start");
        }
        {
            std::cout<<"User status: START\n";
        }
}
void SelectRoleHandle(TgBot::Bot& bot,TgBot::Message::Ptr message,user& user,long long chat_id){//фунция выбора роли
    if(message->text=="Ученик"){
            user.ROLE=student;
            auto keyboard=InlineButton_Add_Role(classes_map);
            bot.getApi().sendMessage(chat_id,"Выбери свой класс",nullptr,0,keyboard);//выводим пользователю инлайн кнопки с классами 
            user.user_status=SELECT_CLASS;
            
        }
        else if(message->text=="Учитель") {
            user.ROLE=teacher;
            auto keyboard=InlineButton_Add_Role(teachers_map);
            bot.getApi().sendMessage(chat_id,"Выберите себя",nullptr,0,keyboard);//выводим пользователю инлайн кнопки с именами учителей 
            user.user_status=SELECT_TEACHER;
        }
    else{
        auto keyboard=Button_Add(buttonRole);
        bot.getApi().sendMessage(chat_id,"Пожалуйста выберите свою роль!",nullptr,0,keyboard);//выводим кнопки пользователю с выбором роли
    }
        {
            std::cout<<"User status: SelectRole\n";
        }
}
void InlineHangle(TgBot::Bot& bot,TgBot::Message::Ptr message,user& user,long long chat_id){
    if(message->text=="Мое расписание"){
                auto keyboard = InlineButton_Add(buttonDay);
                bot.getApi().sendMessage(chat_id,"День недели?",nullptr,0,keyboard);//выводим инлайн кнопки дней недели
                user.user_status = GET_SCHEDULE;
    }
    else if(message->text=="Мое расписание сегодня"){
            int day=DAY(); bool num=numeratoring(); std::vector<int> INDEX;
            std::string schedule=Day_name(day);
            printSchedule(bot,user,chat_id,day,num);
    }
            {
                std::cout<<"User status: Inline\n";
            }
}
void get_scheduleHangle(TgBot::Bot& bot, TgBot::CallbackQuery::Ptr query,user& user,long long chat_id){
    if (!query || query->data.empty()) return; // Если данных нет, ничего не делаем

    try {
        int day = std::stoi(query->data); // stoi безопаснее для int, чем stoll
        bool num = numeratoring();
        std::vector<int> INDEX;
        std::string schedule = num ? "Числитель:\n" : "Знаменатель:\n";
        
        printSchedule(bot, user, chat_id, day, num);
        auto keyboard=Button_Add(buttonExit);
        bot.getApi().sendMessage(chat_id,"Назад?",nullptr,0,keyboard);
    } catch (...) {
        bot.getApi().sendMessage(chat_id, "Ошибка данных. Попробуйте еще раз.");
    }
        
    std::cout<<"User status: Get_schedule\n";
}
void Select_Teacher_ClassHangle(TgBot::Bot& bot, TgBot::CallbackQuery::Ptr query,user& user,long long chat_id){
    std::vector<int> INDEX; 
        std::string schedule;
        user.ID=std::stoll(query->data);//переводим полученые данные в id
        auto keyboard = Button_Add_Down(buttonSchedule);
        bot.getApi().sendMessage(chat_id,"Что смотрим?",nullptr,0,keyboard);//выводим кнопки с выбором расписания
        user.user_status=INLINE;
}
void UserState(TgBot::Bot& bot, TgBot::Message::Ptr message, TgBot::CallbackQuery::Ptr query, user& user, long long chat_id) {//функция обработки статуса пользователя
    //если кнопка назад
    if (message && (message->text == "Назад" || message->text == "назад")) {
        if (user.user_status == INLINE || user.user_status == SELECT_CLASS || user.user_status == SELECT_TEACHER) {
            user.user_status = SELECT_ROLE;
            auto keyboard = Button_Add(buttonRole);
            bot.getApi().sendMessage(chat_id, "Выберите свою роль:", nullptr, 0, keyboard);
        } 
        else if (user.user_status == GET_SCHEDULE) {
            user.user_status = INLINE;
            auto keyboard = Button_Add_Down(buttonSchedule);
            bot.getApi().sendMessage(chat_id, "Что смотрим?", nullptr, 0, keyboard);
        }
        return; // Выходим, чтобы не срабатывал switch ниже
    }
    //eсли пришло текстовое сообщение
    if (message) {
        switch (user.user_status) {
            case START:        StartHandle(bot, message, user, chat_id); break;
            case SELECT_ROLE:  SelectRoleHandle(bot, message, user, chat_id); break;
            case INLINE:       InlineHangle(bot, message, user, chat_id); break;
            default:
                bot.getApi().sendMessage(chat_id, "Пожалуйста, используйте кнопки."); 
                break;
        }
    } 
    //eсли пришло нажатие инлайн кнопки
    else if (query) {
        switch (user.user_status) {
            case SELECT_CLASS:
            case SELECT_TEACHER: Select_Teacher_ClassHangle(bot, query, user, chat_id); break;
            case GET_SCHEDULE:   get_scheduleHangle(bot, query, user, chat_id); break;
            default: break;
        }
    }
}
void CallBackHangle(TgBot::Bot& bot, TgBot::CallbackQuery::Ptr query,user& user,long long chat_id){//функция обработки кнопок(инлайн)
    UserState(bot,nullptr,query,user,chat_id);
    std::cout<<"User status: callback\n";
}
void runBot(TgBot::Bot& bot){
    bot.getEvents().onAnyMessage([&](TgBot::Message::Ptr message){//проверка состояний через апи telegram
        long long chat_id=message->chat->id;//сохранение айди пользователя
        if(user_map.count(chat_id)==0){
            user_map[chat_id].user_status=START;//если сообщений нет, состояние старт
        }
        auto &user = user_map[chat_id];
        UserState(bot,message,nullptr,user,chat_id);
    });
    bot.getEvents().onCallbackQuery([&](TgBot::CallbackQuery::Ptr query){
        bot.getApi().answerCallbackQuery(query->id);//обработчик кнопок
        long long chat_id = query->message->chat->id;//айди пользователя
        auto &user = user_map[query->message->chat->id];

        //ИНЛАЙН КНОПКИ ПРОВЕРКА НАЖАТЫХ
        CallBackHangle(bot,query,user,chat_id);
    });
    


    try {
        std::cout << "Bot username: " << bot.getApi().getMe()->username << std::endl;
        TgBot::TgLongPoll longPoll(bot, 100, 1);
        while (true) {
            longPoll.start();
        }
    } catch (TgBot::TgException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}