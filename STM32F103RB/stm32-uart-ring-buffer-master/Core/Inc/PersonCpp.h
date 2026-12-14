#ifndef PERSONCPP_H
#define PERSONCPP_H
#include <cstdint>

#pragma once

class PersonCpp
{
public:
    PersonCpp(char* name, char* surname, uint8_t age): name(name), surname(surname), age(age) {}
    char*getName();
    char*getSurname();
    uint8_t getAge();
    ~PersonCpp();

private:
    char* name;
    char* surname;
    uint8_t age;
};

#endif