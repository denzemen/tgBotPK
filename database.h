#pragma once
#include <iostream>
#include <pqxx/pqxx> 
#include <unordered_map>
#include <vector>
#include "struct.h"
void DataBase(
    std::unordered_map<int, teachers> &teachers_map,
    std::unordered_map<int, subjects> &subjects_map,
    std::unordered_map<int, classes> &classes_map,
    std::vector<lessons> &vec_lesson);