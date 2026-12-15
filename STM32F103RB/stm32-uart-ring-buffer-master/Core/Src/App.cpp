#include "App.h"
#include "PersonCpp.h"
#include "stm32f1xx_hal.h"

void Application::run() {
    char name[] = "John";
    char surname[] = "Doe";
    PersonCpp person(name, surname, 30);
    char *personName = person.getName();
    while (1) {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
        HAL_Delay(1000);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
        HAL_Delay(1000);
    }
}

extern "C" void AppRun(void) {
    Application app;
    app.run();
}
