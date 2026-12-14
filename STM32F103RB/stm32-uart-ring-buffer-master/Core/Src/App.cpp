#include "App.h"
#include "main.h"
#include "UartRingbuffer.h"

class Application {
public:
    explicit Application(const char *city) : city_(city) {}
    void run() {
        while (1) {
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
            HAL_Delay(1000);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            HAL_Delay(1000);
            if (IsDataAvailable()) {
                (void)Uart_read();
                Uart_sendstring(city_);
            }
        }
    }
private:
    const char *city_;
};

extern "C" void AppRun(const char *city) {
    Application app(city);
    app.run();
}
