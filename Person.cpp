#include "Person.h"
#include <cstdio>
#include <sstream>

void printPerson(const Person& p)
{
    printf("Date: %s, Time: %s, Info: %s, Action: %s, Name: %s\n", p.date.c_str(), p.time.c_str(), p.info.c_str(), p.action.c_str(), p.name.c_str());
}

void parsePerson(const char* buf, Person& p)
{
    std::istringstream iss(buf);
    iss >> p.date >> p.time >> p.info >> p.action >> p.name;
}