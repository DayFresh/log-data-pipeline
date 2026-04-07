#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "Person.h"
#include "Analyzer.h"
#include "DB.h"

int main() {
    std::ifstream file("C:\\TestLogData\\LogFile.txt");

    if (!file.is_open()) {
        std::cout << "파일 열기 실패\n";
        return 1;
    }

    std::cout << "파일 열기 성공\n";

    std::vector<Person> persons;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        Person p;
        parsePerson(line.c_str(), p);

        persons.push_back(p);
    }

    file.close();

    // 확인 출력
    for (const auto& p : persons) {
        printPerson(p);
    }

    CreateActionResult(persons);
    CreateAnomalyReport(persons);
    CreateErrorLogReport(persons);
    InsertToDB(persons);

    return 0;
}