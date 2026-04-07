#pragma once
#include <string>

struct Person {
public:
	std::string date;
	std::string time;
	std::string info;
	std::string action;
	std::string name;
};

void printPerson(const Person& p);
void parsePerson(const char* buf, Person& p);