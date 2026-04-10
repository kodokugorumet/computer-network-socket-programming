# Computer Network - Socket Programming

컴퓨터네트워크 과제: C 소켓 프로그래밍을 활용한 클라이언트-서버 통신 구현

## Overview

| 문제 | 주제 | 소켓 유형 | 설명 |
|------|------|-----------|------|
| Q1 | Unix Domain Socket | `AF_UNIX` | 단방향 메시지 전송 |
| Q2 | TCP Echo Chat | `AF_INET` | 양방향 메시지 교환 |
| Q3 | Multi-Service Server | `AF_INET` | 메뉴 기반 다중 서비스 제공 |

## Q1 - Unix Domain Socket (단방향 통신)

Unix Domain Socket(`AF_UNIX`)을 사용한 단방향 메시지 전송 프로그램.

- 클라이언트가 표준 입력으로 메시지를 입력하면 서버로 전송
- 서버는 수신한 메시지를 출력
- `\quit` 입력 시 연결 종료

```bash
gcc -o q1_server Q1_server.c && gcc -o q1_client Q1_client.c
./q1_server &
./q1_client
```

## Q2 - TCP 양방향 메시지 교환

TCP 소켓(`AF_INET`)을 사용한 양방향 턴 기반 채팅 프로그램.

- 서버와 클라이언트가 번갈아가며 메시지를 주고받음
- 수신 메시지는 `[YOU]` 접두사와 함께 출력
- 포트 번호: `1557`
- `\quit` 입력 시 연결 종료

```bash
gcc -o q2_server Q2_server.c && gcc -o q2_client Q2_client.c
./q2_server &
./q2_client
```

## Q3 - 메뉴 기반 다중 서비스 서버

TCP 소켓 기반의 다중 서비스 서버로, 클라이언트에게 3가지 서비스를 제공한다.

### 서비스 목록

| 번호 | 서비스 | 설명 |
|------|--------|------|
| 1 | Get Current Time | 서버의 현재 시간 반환 |
| 2 | Download File | 파일 다운로드 (`Book.txt`, `Linux.png`) |
| 3 | Echo Server | 입력한 메시지를 그대로 반환 |

### 파일 전송 프로토콜

파일 다운로드 시 다음 순서로 데이터를 전송한다:

1. 파일 이름 길이 (4바이트, network byte order)
2. 파일 이름 (가변 길이)
3. 파일 크기 (4바이트, network byte order)
4. 파일 데이터 (바이너리)

```bash
gcc -o q3_server Q3_server.c && gcc -o q3_client Q3_client.c
./q3_server &
./q3_client
```

## Environment

- OS: Linux
- Language: C
- Compiler: GCC
