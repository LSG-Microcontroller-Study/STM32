/* MyObject.h */
#ifndef MYOBJECT_H
#define MYOBJECT_H

typedef struct
{
    int dummy;
} MyObject;

void MyObject_init(MyObject* self);
const char* MyObject_hello(MyObject* self);

#endif /* MYOBJECT_H */

