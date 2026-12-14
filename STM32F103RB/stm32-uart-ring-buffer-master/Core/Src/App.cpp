#include "App.h"
#include "stm32f1xx_hal.h"

class Application {
  public:
    void run() {
        while (1) {
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
            HAL_Delay(1000);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_Delay(1000);
        }
    }
};

extern "C" void AppRun(void) {
    Application app;
    app.run();
}
