#pragma once
#include <fmt/core.h>
#include <string>

//классы
class teachers{
    int id;
    std::string teacher_name;
    public:
    teachers(){}
    teachers(int ID,std::string n):id(ID),teacher_name(n){}
    std::string get_name() const {
        return teacher_name;
    }
    int get_id() const{
        return id;
    }
    
};

class subjects{
    int id;
    std::string subject_name;
    public:
    subjects(){}
    subjects(int ID,std::string n):id(ID),subject_name(n){}
    std::string get_name() const{
        return subject_name;

    }
    int get_id() const{
        return id;
    }
    
};

class classes{
    int id;
    std::string class_name;
    public:
    classes(){}
    classes(int ID,std::string c):id(ID),class_name(c){}
    std::string get_name() const{
        return class_name;
    }
    int get_id() const{
        return id;
    }
    
};

class lessons{
    public:
    teachers* teacher;
    subjects* subject;
    classes* classs;
    int num_day;
    bool numerator;
    int num_room;
    double numless;
    public:
    lessons(teachers* t, subjects* s,classes* clas, int room,double num_less,int day,bool num):teacher(t),subject(s),classs(clas),num_room(room),numless(num_less),num_day(day),numerator(num){}
    void print(){
        std::cout<<teacher->get_name()<<"   "<<subject->get_name()<<"   "<<classs->get_name();
        std::cout<<"    "<<num_room<<"  "<<numless<<"   "<<num_day;
        if(numerator) std::cout<<"  Числитель)))\n";
        else std::cout<<"  Знаменатель)))\n";
    }
    std::string get_schedule() const {
    // 1. Красивые иконки цифр для уроков 1-8
    std::string num_emoji;
    int n = (int)numless;
    if (n == 1) num_emoji = "1️⃣";
    else if (n == 2) num_emoji = "2️⃣";
    else if (n == 3) num_emoji = "3️⃣";
    else if (n == 4) num_emoji = "4️⃣";
    else if (n == 5) num_emoji = "5️⃣";
    else if (n == 6) num_emoji = "6️⃣";
    else if (n == 7) num_emoji = "7️⃣";
    else if (n == 8) num_emoji = "8️⃣";
    else num_emoji = "🔹";

    // 2. Форматируем строку (Предмет - Учитель - Кабинет)
    // Используем жирный шрифт для предмета и моноширинный для кабинета
    return fmt::format(
        "{0} *{1}*\n"
        "┣ 👤 _{2}_\n"
        "┗ 🚪 Кабинет: `{3}`\n\n",
        num_emoji,
        subject->get_name(),
        teacher->get_name(),
        num_room
    );
}
    
};
//функции
bool numeratoring()
{ // ставим дату начала 9 марта 2026 года 00:00 ЗНАМЕНАТЕЛь
    std::tm start_date = {0};
    start_date.tm_year = 2026 - 1900;
    start_date.tm_mon = 2;
    start_date.tm_mday = 9;
    start_date.tm_hour = 0;
    start_date.tm_min = 0;
    start_date.tm_sec = 0;

    std::time_t start_time = std::mktime(&start_date);
    std::time_t now = std::time(nullptr);
    double seconds_passed = std::difftime(now, start_time);
    if (((int)seconds_passed / 604800) % 2 == 1)
        return true;
    else
        return false;
}
int DAY()
{
    std::time_t t = std::time(nullptr);
    std::tm *now = std::localtime(&t);
    int day = now->tm_wday;
    if (day == 0)
        return 7;
    return day;
}
std::string Day_name(int dayy){
    switch (dayy)
    {
    case 1:
        return "Понедельник:\n";
    case 2:
        return "Вторник:\n";
    case 3:
        return "Среда:\n";
    case 4:
        return "Четверг:\n";
    case 5:
        return "Пятница:\n";
    case 6:
        return "Суббота:\n";
    case 7:
        return "Воскресенье:\n";
    default:
        return "none";
    }
}
//структуры 
enum state{
    START,//1
    SELECT_ROLE,//2
    SELECT_CLASS,//3
    SELECT_TEACHER,//4
    INLINE,//5
    GET_SCHEDULE_NOW,//6
    GET_SCHEDULE,//7
    EXIT//8

};
enum role{
    teacher,
    student
};
struct user{
    state user_status;
    long long ID;
    role ROLE;
};

//все мапы
std::unordered_map<int, teachers> teachers_map;
std::unordered_map<int, subjects> subjects_map;
std::unordered_map<int, classes> classes_map;
std::vector<lessons> vec_lesson;
std::unordered_map<long long, user> user_map;
//поиск
std::vector<int> search_teacher(std::vector<lessons> &lesson, int id_teacher);

std::vector<int> search_teacher_day(std::vector<lessons> &lesson, int id_teacher, int day, bool num);

std::vector<int> search_classes(const std::vector<lessons> &lesson, int id_class);

std::vector<int> search_classes_day(const std::vector<lessons> &lesson, int id_class, int day, bool num);
