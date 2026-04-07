#include "DB.h"

PGconn* ConnectDB()
{
    const char* conninfo = "host=localhost port=5432 dbname=logdb user=postgres password=1234";

    PGconn* conn = PQconnectdb(conninfo);

    if (PQstatus(conn) != CONNECTION_OK) {
        std::cout << "DB 연결 실패: " << PQerrorMessage(conn) << std::endl;
        return nullptr;
    }

    std::cout << "DB 연결 성공\n";
    return conn;
}

void CreateTableIfNotExists(PGconn* conn)
{
    const char* query =
        "CREATE TABLE IF NOT EXISTS logs ("
        "id SERIAL PRIMARY KEY, "
        "date TEXT, "
        "time TEXT, "
        "info TEXT, "
        "action TEXT, "
        "name TEXT"
        ");";

    PGresult* res = PQexec(conn, query);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cout << "테이블 생성 실패: " << PQerrorMessage(conn) << std::endl;
    }
    else {
        std::cout << "테이블 확인/생성 완료\n";
    }

    PQclear(res);
}

void InsertToDB(const std::vector<Person>& persons)
{
    PGconn* conn = ConnectDB();
    if (!conn) return;

    CreateTableIfNotExists(conn);

    const char* query =
        "INSERT INTO logs (date, time, info, action, name) "
        "VALUES ($1, $2, $3, $4, $5);";

    for (const auto& p : persons) {
        const char* paramValues[5];

        paramValues[0] = p.date.c_str();
        paramValues[1] = p.time.c_str();
        paramValues[2] = p.info.c_str();
        paramValues[3] = p.action.c_str();
        paramValues[4] = p.name.c_str();

        PGresult* res = PQexecParams(
            conn,
            query,
            5,          // 파라미터 개수
            nullptr,    // 타입
            paramValues,
            nullptr,
            nullptr,
            0
        );

        if (PQresultStatus(res) != PGRES_COMMAND_OK) {
            std::cout << "Insert 실패: " << PQerrorMessage(conn) << std::endl;
        }

        PQclear(res);
    }

    PQexec(conn, "COMMIT");

    PQfinish(conn);
}