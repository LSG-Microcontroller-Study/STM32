#include "InitProgram.hpp"
#include <stdio.h>
#include "main.h"
#include "MyObject.hpp"

void InitProgram::initProgram()
{
    printf("Sono dentro initProgram()\n");
    while (1)
    {
        HAL_Delay(1000);
        MyObject obj;
        printf(obj.getMessage());
    }
}

// Questa è la funzione che puoi chiamare da C
extern "C" void runInitProgram()
{
    InitProgram obj;
    obj.initProgram(); // chiama il metodo della classe
}
