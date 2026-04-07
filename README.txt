Log Data Processing Pipeline (C++ / PostgreSQL)
### 프로젝트 개요 ###
로그 파일을 파싱하여 데이터를 가공하고, 분석 결과를 생성한 뒤 PostgreSQL 데이터베이스에 적재하는 데이터 처리 파이프라인을 구현한 프로젝트입니다.

### 개발 환경 ###
* Language: C++
* DB: PostgreSQL (libpq)
* IDE: Visual Studio 2026

### 프로젝트 구조 ###
/Project
 ├── main.cpp
 ├── Person.h
 ├── Parser.cpp
 ├── Analyzer.cpp
 ├── DB.cpp
 └── LogFile.txt

### 데이터 처리 흐름 ###
LogFile.txt
   ↓
파일 읽기
   ↓
파싱 (struct Person)
   ↓
데이터 분석
   ├── action 집계
   ├── 이상 로그인 탐지
   └── ERROR 로그 추출
   ↓
결과 파일 생성 (txt)
   ↓
PostgreSQL 적재

### 주요 기능
##### 로그 파싱 #####
* 공백 기반 로그 데이터를 파싱하여 구조체(Person)로 변환

##### Action 집계 #####
* 이벤트(action)별 발생 횟수 집계
* 결과 파일: action_result.txt

### 이상 탐지 (Anomaly Detection)
* 동일 사용자 로그인 실패 3회 이상 탐지
* 결과 파일: anomaly.txt

##### ERROR 로그 추출 #####
* ERROR 레벨 로그 필터링 및 정리
* 결과 파일: error_log.txt

### 5. PostgreSQL 데이터 적재
* libpq를 이용한 DB 연결
* PQexecParams를 활용한 파라미터 기반 insert 처리
* 테이블이 없을 경우 자동 생성

##### DB 테이블 구조 #####
CREATE TABLE IF NOT EXISTS logs (
    id SERIAL PRIMARY KEY,
    date TEXT,
    time TEXT,
    info TEXT,
    action TEXT,
    name TEXT
);

##### 실행 방법 #####
1. PostgreSQL 실행
2. Visual Studio에서 libpq 설정

   * include 디렉토리 추가
   * lib 디렉토리 추가
   * libpq.lib 링크
3. 프로그램 실행