#include "PersonCpp.h"
#include <cstdint>

PersonCpp::PersonCpp(char *name, char *surname, uint8_t age)
    : name(name), surname(surname), age(age) {}
char *PersonCpp::getName() { return name; }
char *PersonCpp::getSurname() { return surname; }
uint8_t PersonCpp::getAge() { return age; }

PersonCpp::~PersonCpp() {}