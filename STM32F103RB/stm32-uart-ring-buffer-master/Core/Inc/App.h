#ifndef APP_H
#define APP_H

#ifdef __cplusplus
class Application {
public:
    void run();
};

extern "C" {
#endif
void AppRun(void);
#ifdef __cplusplus
}
#endif

#endif
