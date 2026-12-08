# R6 에이전트 소프트웨어 설계서

## 요구사항

### 과제 PDF에 명시된 요구사항

- **R6 에이전트 (6쪽)** — Tab 키로 에이전트 조작을 전환한다. 에이전트가 대신 이동하고 발사하며, HUD에는 현재 누가 조작하는지 표시한다.

[과제 PDF](../term-project-part3-yourfeaturev1.pdf)

### Visual Studio 구현의 동작 기준

| 항목 | 동작 |
| --- | --- |
| R6 선택 | F5 메뉴에서 R6를 선택해 Enter를 누르면 AI가 켜진다. 다른 모드에서 R6를 선택하면 새 라운드가 시작된다. |
| Tab 전환 | R6 모드에서 Tab을 누를 때마다 사람 조작과 에이전트 조작을 전환한다. |
| 목표 선택 | 살아 있는 적 중 y좌표가 가장 큰 적을 고른다. y좌표가 같으면 플레이어의 가로 중심에 더 가까운 적을 고른다. |
| 이동과 발사 | 목표와의 가로 차이가 12픽셀을 넘으면 목표 쪽으로 이동한다. 적이 있으면 이동 중에도 발사를 요청한다. 실제 발사는 기존 발사 대기 시간을 따른다. |
| HUD | 조작 상태에 따라 `AI ON`과 `AI OFF`를 표시한다. |

## 조작 모드 상태도

```mermaid
stateDiagram-v2
    state "기본 게임 또는 다른 기능" as Other
    state "R6 사람 조작 · AI OFF" as Human
    state "R6 에이전트 조작 · AI ON" as Agent
    [*] --> Other: 게임 시작
    Other --> Agent: F5 메뉴에서 R6 확정
    Agent --> Human: Tab
    Human --> Agent: Tab 또는 F5 메뉴에서 R6 재선택
    Human --> Other: 다른 기능 선택
    Agent --> Other: 다른 기능 선택
```

## 프레임 흐름도

```mermaid
flowchart TD
    Start(["프레임 시작"]) --> Events["창 이벤트 처리와 조작 모드 반영"]
    Events --> Menu{"기능 메뉴가 열려 있나?"}
    Menu -- 예 --> Draw
    Menu -- 아니오 --> Playing{"라운드가 Playing인가?"}
    Playing -- 아니오 --> Ended["종료 라운드의 폭발 갱신과 정리"]
    Ended --> Draw
    Playing -- 예 --> Agent{"agentOn_이 참인가?"}
    Agent -- 아니오 --> Keyboard["키보드 Action 사용"]
    Agent -- 예 --> Target["살아 있는 적 중 가장 아래에 있는 목표 선택<br/>같은 줄에서는 가로로 가장 가까운 적 선택"]
    Target --> Found{"목표가 있나?"}
    Found -- 아니오 --> Idle["정지 · 발사 요청 없음"]
    Found -- 예 --> Align{"가로 차이가 12픽셀 이내인가?"}
    Align -- 예 --> Fire["정지하면서 발사 요청"]
    Align -- 아니오 --> Move["목표 쪽으로 이동하면서 발사 요청"]
    Keyboard --> Apply["기존 플레이어 이동과 발사 처리"]
    Idle --> Apply
    Fire --> Apply
    Move --> Apply
    Apply --> Draw["현재 조작 상태를 HUD에 표시"]
    Draw --> End(["프레임 표시"])
```

## 설계 포인트와 예외 상황

- `chooseAgentAction()`은 `const Session&`로 게임 상태를 읽고 `Action`을 반환한다. 사람과 에이전트가 같은 이동 범위 및 발사 대기 시간 처리를 사용한다. [Extension.cpp](Extension.cpp) · [Game.cpp](visual/Game.cpp)
- 편대에 살아 있는 적이 없으면 기본 `Action`을 반환한다. 목표의 y좌표와 가로 거리까지 같으면 순회 중 먼저 찾은 적을 유지한다. [Extension.cpp](Extension.cpp)
- 이름을 입력 중이거나 기능 메뉴를 조작 중이면 일반 Tab 처리에 도달하지 않는다. 라운드가 끝났을 때는 AI 표시를 전환할 수 있어도 게임 업데이트에서 이동과 발사를 처리하지 않는다. [main.cpp](visual/main.cpp) · [Game.cpp](visual/Game.cpp)

실제 코드와 문법 분석은 [R6 구현 코드 문서](R6구현코드.md)에 있다.
