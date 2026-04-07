#include "Analyzer.h"

void CreateActionResult(const std::vector<Person>& persons)
{
    std::map<std::string, int> actionCount;

    // 집계
    for (const auto& p : persons) {
        actionCount[p.action]++;
    }

    // 파일 출력
    std::ofstream out("action_result.txt");

    if (!out.is_open()) {
        std::cout << "결과 파일 생성 실패\n";
        return;
    }

    out << "===== Action Result =====\n";

    for (const auto& pair : actionCount) {
        out << pair.first << " : " << pair.second << "\n";
    }

    out.close();
}

void CreateAnomalyReport(const std::vector<Person>& persons)
{
    std::map<std::string, int> failCount;

    // 로그인 실패 카운트
    for (const auto& p : persons) {
        if (p.action == "LoginFailed") {
            failCount[p.name]++;
        }
    }

    std::ofstream out("anomaly.txt");

    if (!out.is_open()) {
        std::cout << "anomaly 파일 생성 실패\n";
        return;
    }

    out << "===== Anomaly Detection =====\n\n";
    out << "[이상 로그인 탐지]\n\n";

    for (const auto& pair : failCount) {
        if (pair.second >= 3) {
            out << "경고: " << pair.first
                << " 로그인 실패 " << pair.second << "회\n";
        }
    }

    out.close();
}

void CreateErrorLogReport(const std::vector<Person>& persons)
{
    std::ofstream out("error_log.txt");

    if (!out.is_open()) {
        std::cout << "error_log 파일 생성 실패\n";
        return;
    }

    int errorCount = 0;

    out << "===== Error Log =====\n";

    for (const auto& p : persons) {
        if (p.info == "ERROR") {
            out << "Date: " << p.date
                << ", Time: " << p.time
                << ", Action: " << p.action
                << ", Name: " << p.name << "\n";

            errorCount++;
        }
    }

    out << "\n[Error 로그]\n\n";
    out << "총 Error 개수: " << errorCount << "\n";

    out.close();
}