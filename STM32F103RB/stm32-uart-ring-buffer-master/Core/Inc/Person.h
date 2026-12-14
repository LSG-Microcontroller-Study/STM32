
#ifndef PERSON_H
#define PERSON_H
#endif

#include <stdint.h>

struct Person {
    uint8_t age;
    char *name;
    char *surname;
    struct Address *address;
};