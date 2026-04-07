#pragma once
#include "Person.h"
#include <map>
#include <fstream>
#include <vector>
#include <iostream>

void CreateActionResult(const std::vector<Person>& persons);
void CreateAnomalyReport(const std::vector<Person>& persons);
void CreateErrorLogReport(const std::vector<Person>& persons);