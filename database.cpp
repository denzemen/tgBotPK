#include "database.h"
using namespace pqxx;
void DataBase(
    std::unordered_map<int, teachers> &teachers_map,
    std::unordered_map<int, subjects> &subjects_map,
    std::unordered_map<int, classes> &classes_map,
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
            std::cout << "Opened database successfully: " << C.dbname() << std::endl;
        }
        else
        {
            std::cout << "Can't open database" << std::endl;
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
            std::string name = row["name_teacher"].as<std::string>();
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
            std::string name = row["name_subject"].as<std::string>();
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
            std::string name = row["name_class"].as<std::string>();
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

        std::cout << "Operation done successfully" << std::endl;
        C.close();
    }
    catch (const std::exception &e)
    {
       std::cerr << e.what() << std::endl;
    }
}