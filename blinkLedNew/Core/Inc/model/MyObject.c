/* MyObject.c */
#include "MyObject.h"

void MyObject_init(MyObject* self)
{
    (void)self;
}

const char* MyObject_hello(MyObject* self)
{
    (void)self;
    return "Hello World";
}