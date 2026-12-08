# R6 에이전트 소프트웨어 설계서

## 요구사항

### 과제 PDF에 명시된 요구사항

- **R6 에이전트 (6쪽)** — Tab 키로 에이전트 조작을 전환한다. 에이전트가 대신 이동하고 발사하며, HUD에는 현재 누가 조작하는지 표시한다.

[과제 PDF](../term-project-part3-yourfeaturev1.pdf)

### R4R6에 적용한 동작 기준

| 항목 | 동작 |
| --- | --- |
| 초기 상태 | 레벨 1에서 사람 조작으로 시작한다. |
| Tab 전환 | R4 진행 중 Tab을 누를 때마다 사람 조작과 에이전트 조작을 전환한다. 레벨, 점수, 목숨은 유지된다. |
| 목표 선택 | 살아 있는 적 중 y좌표가 가장 큰 적을 고른다. y좌표가 같으면 플레이어의 가로 중심에 더 가까운 적을 고른다. |
| 이동과 발사 | 목표와의 가로 차이가 12픽셀을 넘으면 목표 쪽으로 이동한다. 적이 있으면 이동 중에도 발사를 요청한다. 실제 발사는 기존 발사 대기 시간을 따른다. |
| HUD | 조작 상태에 따라 `AI ON`과 `AI OFF`를 표시한다. |

## 조작 모드 상태도

```mermaid
stateDiagram-v2
    state "R4 사람 조작 · AI OFF" as Human
    state "R6 에이전트 조작 · AI ON" as Agent
    [*] --> Human: 게임 시작
    Agent --> Human: Tab
    Human --> Agent: Tab
```

## 프레임 흐름도

### Tab 입력부터 조작 주체 표시까지

```mermaid
flowchart TD
    Start(["main(): Game 생성, agentOn_ = false"]) --> Events["window.pollEvent()와 Input::handleEvent()"]
    Events --> Name{"game.enteringName()?"}
    Name -- 예 --> Entry["이름 입력 이벤트 처리"]
    Name -- 아니오 --> Tab{"Tab KeyPressed?"}
    Tab -- 예 --> Toggle["Game::toggleAgent()<br/>agentOn_ = !agentOn_"]
    Tab -- 아니오 --> More
    Entry --> More
    Toggle --> More{"대기 중인 이벤트가 있나?"}
    More -- 예 --> Events
    More -- 아니오 --> Window{"window.isOpen()?"}
    Window -- 아니오 --> End(["main() 종료"])
    Window -- 예 --> Input["Input::currentAction()으로 키보드 Action 생성"]
    Input --> Update["Game::update(action, dt)"]
    Update --> Playing{"session_.status() == Status::Playing?"}
    Playing -- 아니오 --> Cleanup["removeAllDead() 후 update 반환"]
    Playing -- 예 --> Mode{"agentOn_?"}
    Mode -- 아니오 --> Human["키보드 Action 유지"]
    Mode -- 예 --> Agent["chooseAgentAction(session_)의<br/>반환값으로 Action 교체"]
    Human --> Move
    Agent --> Move["Player::move(action.move, dt)"]
    Move --> Cool["FireControl::update(dt)"]
    Cool --> Shoot{"action.shoot && FireControl::tryShoot()?"}
    Shoot -- 예 --> Fire["Weapon::fire()로 플레이어 탄환 생성"]
    Shoot -- 아니오 --> Continue
    Fire --> Continue["Game::update()의 나머지 처리"]
    Continue --> Draw
    Cleanup --> Draw["main(): drawKeys(window, game.agentOn())<br/>AI ON 또는 AI OFF 표시"]
    Draw --> Display["window.display()"]
    Display --> Events
```

### chooseAgentAction()의 목표 선택

```mermaid
flowchart TD
    Start(["chooseAgentAction(const Session& session)"]) --> Defaults["기본 Action과 target = nullptr<br/>플레이어 가로 중심 계산"]
    Defaults --> Loop{"다음 적이 있나?"}
    Loop -- 예 --> Alive{"enemy->alive()?"}
    Alive -- 아니오 --> Loop
    Alive -- 예 --> Bounds["enemy->bounds().w로 적의 실제 가로 중심 계산"]
    Bounds --> Better{"첫 후보인가, 더 아래인가,<br/>또는 같은 높이에서 가로로 더 가까운가?"}
    Better -- 예 --> Pick["target = enemy.get()"]
    Better -- 아니오 --> Loop
    Pick --> Loop
    Loop -- 아니오 --> Found{"target != nullptr?"}
    Found -- 아니오 --> Idle(["기본 Action 반환"])
    Found -- 예 --> Difference["목표 중심에서 플레이어 중심을 빼 difference 계산"]
    Difference --> Left{"difference가 -12픽셀보다 작은가?"}
    Left -- 예 --> MoveLeft["action.move = -1"]
    Left -- 아니오 --> Right{"difference가 12픽셀보다 큰가?"}
    Right -- 예 --> MoveRight["action.move = 1"]
    Right -- 아니오 --> Stay["action.move = 0 유지"]
    MoveLeft --> Fire
    MoveRight --> Fire
    Stay --> Fire["action.shoot = true"]
    Fire --> Return(["Action 반환"])
```

세 방향 판단은 코드에서 왼쪽과 오른쪽의 두 `if`로 작성되어 있다. 어느 쪽 조건도 참이 아니면 `Action`의 기본 이동값 0이 유지된다. [Extension.cpp](Extension.cpp) · [Action.hpp](visual/Action.hpp)

## 설계 포인트와 예외 상황

- `chooseAgentAction()`은 `const Session&`로 게임 상태를 읽고 `Action`을 반환한다. 사람과 에이전트가 같은 이동 범위 및 발사 대기 시간 처리를 사용한다. [Extension.cpp](Extension.cpp) · [Game.cpp](visual/Game.cpp)
- 편대에 살아 있는 적이 없으면 기본 `Action`을 반환한다. 목표의 y좌표와 가로 거리까지 같으면 순회 중 먼저 찾은 적을 유지한다. [Extension.cpp](Extension.cpp)
- 이름을 입력 중이면 일반 Tab 처리에 도달하지 않는다. 라운드가 끝났을 때는 AI 표시를 전환할 수 있어도 게임 업데이트에서 이동과 발사를 처리하지 않는다. [main.cpp](visual/main.cpp) · [Game.cpp](visual/Game.cpp)

실제 코드와 문법 분석은 [R6 구현 코드 문서](R6구현코드.md)에 있다.
