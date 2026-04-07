#pragma once
#include <iostream>
#include <libpq-fe.h>
#include <vector>
#include "Person.h"

PGconn* ConnectDB();
void InsertToDB(const std::vector<Person>& persons);