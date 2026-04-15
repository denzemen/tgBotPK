#include <iostream>
#include <unordered_map>
#include <tgbot/tgbot.h>
#include <string>
#include <vector>
#include "app.h"
#include "struct.h"
#include <ctime>
using namespace std;
using namespace pqxx;
using namespace std::chrono;

std::vector<int> search_teacher(std::vector<lessons> &lesson, int id_teacher)
{
    std::vector<int> INDEX;
    for (size_t i = 0; i < lesson.size(); i++)
    {
        if (
            lesson[i].teacher->get_id() == id_teacher)
            INDEX.push_back(i);
    }
    return INDEX;
}

std::vector<int> search_teacher_day(std::vector<lessons> &lesson, int id_teacher, int day, bool num)
{
    std::vector<int> INDEX;
    for (size_t i = 0; i < lesson.size(); i++)
    {
        if (
            lesson[i].teacher->get_id() == id_teacher &&
            lesson[i].num_day == day &&
            lesson[i].numerator == num)
            INDEX.push_back(i);
    }
    return INDEX;
}

std::vector<int> search_classes(const std::vector<lessons> &lesson, int id_class)
{
    std::vector<int> INDEX;
    for (size_t i = 0; i < lesson.size(); i++)
    {
        if (
            lesson[i].classs->get_id() == id_class)
            INDEX.push_back(i);
    }
    return INDEX;
}

std::vector<int> search_classes_day(const std::vector<lessons> &lesson, int id_class, int day, bool num)
{
    std::vector<int> INDEX;
    for (size_t i = 0; i < lesson.size(); i++)
    {
        if (
            lesson[i].classs->get_id() == id_class &&
            lesson[i].num_day == day &&
            lesson[i].numerator == num)
            INDEX.push_back(i);
    }
    return INDEX;
}
void DataBase(
    unordered_map<int, teachers> &teachers_map,
    unordered_map<int, subjects> &subjects_map,
    unordered_map<int, classes> &classes_map,
    std::vector<lessons> &vec_lesson)
{
    std::string sql;
    try
    {
        connection C("dbname = TGbotDatabase01 user = postgres password = 1526 \
        hostaddr = 127.0.0.1 port = 5432");

        // ПРОВЕРКА ЗАПУСКА
        if (C.is_open())
        {
            std::cout << "Opened database successfully: " << C.dbname() << endl;
        }
        else
        {
            std::cout << "Can't open database" << endl;
        }

        // ВЫБОРКА 1!
        sql = R"(
        SELECT id, name_teacher FROM teachers;
      )";
        nontransaction N(C);
        result R = N.exec(sql);

        for (const auto &row : R)
        {
            // ЗАНОС УЧИТЕЛЯ В КЛАСС УЧИТЕЛЯ
            int id = row["id"].as<int>();
            string name = row["name_teacher"].as<string>();
            teachers_map[id] = teachers(id, name);
        }

        // ВЫБОРКА 2!
        sql = R"(
        SELECT id, name_subject FROM subject;
      )";
        R = N.exec(sql);
        for (const auto &row : R)
        {
            // ЗАНОС предмета В КЛАСС предметы
            int id = row["id"].as<int>();
            string name = row["name_subject"].as<string>();
            subjects_map[id] = subjects(id, name);
        }

        // ВЫБОРКА 3!
        sql = R"(
        SELECT id, name_class FROM classes;
      )";
        R = N.exec(sql);
        for (const auto &row : R)
        {
            // ЗАНОС класса В КЛАСС классы
            int id = row["id"].as<int>();
            string name = row["name_class"].as<string>();
            classes_map[id] = classes(id, name);
        }

        // ВЫБОРКА 4!
        sql = R"(
        SELECT teacher_id, subject_id, class_id, room_id, num_less_id, days, numerator
        FROM schedule;
      )";
        // R = N.exec(sql);
        // for (auto row : R)
        // {
        //     cout << row["teacher_id"].as<int>() << " ";
        //     cout << row["subject_id"].as<int>() << " ";
        //     cout << row["class_id"].as<int>() << endl;
        // }
        R = N.exec(sql);
        for (const auto &row : R)
        {
            teachers *t = &teachers_map.at(row["teacher_id"].as<int>()); // at для проверки, если такого объекта нет, код вернет ошибку, а не создаст новый
            subjects *s = &subjects_map.at(row["subject_id"].as<int>());
            classes *c = &classes_map.at(row["class_id"].as<int>());
            // ЗАНОС расписания В КЛАСС расписание
            vec_lesson.emplace_back( // создание объекта lesson сразу в векторе
                t, s, c,
                row["room_id"].as<int>(),
                row["num_less_id"].as<double>(),
                row["days"].as<int>(),
                row["numerator"].as<bool>());
        }

        std::cout << "Operation done successfully" << endl;
        C.close();
    }
    catch (const std::exception &e)
    {
        cerr << e.what() << std::endl;
    }
}

void student_menu(
    unordered_map<int, teachers> &teachers_map,
    unordered_map<int, subjects> &subjects_map,
    unordered_map<int, classes> &classes_map,
    std::vector<lessons> &vec_lesson

)
{
    int choice;
    int id_class, id_teacher;
    std::vector<int> INDEX;
    std::cout << "Супер! Выбери свой класс из списка:\n";
    for (auto &clas : classes_map)
    {

        std::cout << "[" << clas.second.get_id() << "]   " << clas.second.get_name() << "\n";
    }

    std::cin >> choice;
    id_class = classes_map[choice].get_id();
    std::cout << "Запомнил!\n";
    while (true)
    {
        std::cout << "Что посмотрим?\n";
        std::cout << "[1] Мое расписание\n[2] Мое расписание сегодня\n[3] Назад";
        std::cin >> choice;
        if (choice == 1)
        {
            std::cout << "Вот расписание для " << id_class << "\n";
            INDEX = search_classes(vec_lesson, id_class);
            std::cout << "УЧИТЕЛЬ     УРОК        КЛАСС     АУДИТОРИЯ    НОМЕР УРОКА      ДЕНЬ    Числитель/Знаменатель\n";
            for (auto &less : INDEX)
            {
                vec_lesson[less].print();
            }
            std::cout << "\n";
        }
        else if (choice == 2)
        {
            std::cout << "Вот расписание для " << id_class << " сегодня:\n";
            INDEX = search_classes_day(vec_lesson, id_class, 1, numeratoring());
            std::cout << "УЧИТЕЛЬ     УРОК        КЛАСС     АУДИТОРИЯ    НОМЕР УРОКА      ДЕНЬ    Числитель/Знаменатель\n";
            for (auto &less : INDEX)
            {
                vec_lesson[less].print();
            }
            std::cout << "\n";
        }
        else if (choice == 3)
        {
            break;
        };
        std::cout << "[1]Назад\n";
        std::cin >> choice;
        if (choice == 1)
            continue;
    }
}

void teacher_menu(
    unordered_map<int, teachers> &teachers_map,
    unordered_map<int, subjects> &subjects_map,
    unordered_map<int, classes> &classes_map,
    std::vector<lessons> &vec_lesson)
{
    int choice;
    int id_class, id_teacher;
    std::vector<int> INDEX;
    std::cout << "Супер! Выберите себя из списка:\n";
    for (auto &teacher : teachers_map)
    {

        std::cout << "[" << teacher.second.get_id() << "]   " << teacher.second.get_name() << "\n";
    }
    std::cin >> choice;
    id_teacher = teachers_map[choice].get_id();
    std::cout << "Запомнил!\n";
    while (true)
    {
        std::cout << "Что посмотрим?\n";
        std::cout << "[1] Мое расписание\n[2] Мое расписание сегодня\n[3] Назад";
        std::cin >> choice;
        if (choice == 1)
        {
            std::cout << "Вот расписание для " << id_teacher << "\n";
            INDEX = search_teacher(vec_lesson, id_teacher);
            std::cout << "УЧИТЕЛЬ     УРОК        КЛАСС     АУДИТОРИЯ    НОМЕР УРОКА      ДЕНЬ    Числитель/Знаменатель\n";
            for (auto &less : INDEX)
            {
                vec_lesson[less].print();
            }
            std::cout << "\n";
        }
        else if (choice == 2)
        {
            std::cout << "Вот расписание для " << id_teacher << " сегодня:\n";
            INDEX = search_teacher_day(vec_lesson, id_teacher, 1, numeratoring());
            std::cout << "УЧИТЕЛЬ     УРОК        КЛАСС     АУДИТОРИЯ    НОМЕР УРОКА      ДЕНЬ    Числитель/Знаменатель\n";
            for (auto &less : INDEX)
            {
                vec_lesson[less].print();
            }
            std::cout << "\n";
        }
        else if (choice == 3)
        {
            break;
        };
        std::cout << "[1]Назад\n";
        std::cin >> choice;
        if (choice == 1)
            continue;
    }
}
void start_menu(unordered_map<int, teachers> &teachers_map,
                unordered_map<int, subjects> &subjects_map,
                unordered_map<int, classes> &classes_map,
                std::vector<lessons> &vec_lesson)
{
    int choice;
    int id_class, id_teacher;
    std::vector<int> INDEX;
    std::cout << "Привет!";
    while (true)
    {
        std::cout << "Давай определимся кто ты? \n";
        std::cout << "[1]Ученик\n[2]Учитель\n";
        std::cin >> choice;
        if (choice == 1)
        {
            student_menu(teachers_map, subjects_map, classes_map, vec_lesson);
        }
        else if (choice == 2)
        {
            teacher_menu(teachers_map, subjects_map, classes_map, vec_lesson);
        }
    }
}
int main(int argc, char *argv[])
{

    // ЗАПУСК БД
    unordered_map<int, teachers> teachers_map;
    unordered_map<int, subjects> subjects_map;
    unordered_map<int, classes> classes_map;
    std::vector<lessons> vec_lesson;

    DataBase(teachers_map, subjects_map, classes_map, vec_lesson);
    start_menu(teachers_map, subjects_map, classes_map, vec_lesson);
    // РАБОТА С ТЕЛЕГРАМОМ
    // TgBot::Bot bot("8490553047:AAEcikQmdCIWkeUZiKH6IgOTD3qGjxs-JZk");
}