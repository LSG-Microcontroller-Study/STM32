#pragma once


// Classe astratta: contiene un metodo concreto getMessage() e
// un destruttore puro (=0) per rimanere astratta.
class MyAbstractObject {
public:
    // Metodo concreto, già definito nell’header: restituisce un messaggio fisso
    const char* getMessage() {
        return "hello world\n";
    }

    // Per rendere la classe astratta, dichiariamo il distruttore come puro.
    // È comunque obbligatorio fornire una sua definizione (anche vuota).
    virtual ~MyAbstractObject() = 0;
};


