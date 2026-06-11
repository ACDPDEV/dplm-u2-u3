#include <string>
using namespace std;


#ifndef OBJECT_H
#define OBJECT_H

// ESTRUCTURA DE DATOS
struct Person {
    string dni;
    string name;
    string surname;
    char gender;

    string asString() const {
        return dni + " " + name + " " + surname + " " + gender;
    }
};

#endif
