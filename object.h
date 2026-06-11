#ifndef OBJECT_H
#define OBJECT_H

#include <string>

struct Person {
    std::string dni;
    std::string name;
    std::string surname;
    char gender;

    std::string asString() const {
        return dni + " " + name + " " + surname + " " + gender;
    }
};

#endif
