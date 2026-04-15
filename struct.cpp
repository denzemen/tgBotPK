#include "struct.h"
#include <vector>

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
