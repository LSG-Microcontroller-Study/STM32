#ifndef INIT_PROGRAM_HPP
#define INIT_PROGRAM_HPP

class InitProgram {
public:
    void initProgram();  // Metodo da eseguire
};

// Questa è l'unica cosa visibile da C
extern "C" void runInitProgram();

#endif




