# `main()` 상태도

`SpaceInvaders-Extension/visual/main.cpp`는 창을 초기화한 뒤 매 프레임 **이벤트 처리 → `game.update()` → 화면 그리기** 순서로 실행해요.

```mermaid
stateDiagram-v2
    state "플레이 중" as Playing
    state "기록 순위 확인" as CheckRank
    state "이름 입력" as NameEntry
    state "결과와 순위표 표시" as Results

    [*] --> Playing: 창과 게임 초기화
    Playing --> Playing: R 키로 라운드 초기화
    Playing --> CheckRank: 라운드 종료 (승리 또는 패배)
    CheckRank --> NameEntry: 0점 초과 및 상위 5위 진입
    CheckRank --> Results: 그 외
    NameEntry --> NameEntry: 영문·숫자 입력 또는 Backspace
    NameEntry --> Results: Enter로 기록 저장
    Results --> Playing: R 키로 새 라운드

    Playing --> [*]: Esc 또는 창 닫기
    NameEntry --> [*]: Esc 또는 창 닫기
    Results --> [*]: Esc 또는 창 닫기
```

## 상태 전이 조건

- 목숨이 0 이하이거나 남은 적이 플레이어 높이까지 내려오면 패배해요. 그 외에 남은 적이 없으면 승리해요. [PA4.cpp](SpaceInvaders-Extension/PA4.cpp)
- 라운드가 끝난 프레임에 기록 순위를 바로 확인해요. 이름 입력 중에는 `R`과 `H`도 이름의 글자로 처리돼요. 빈 이름으로 `Enter`를 누르면 `YOU`로 기록돼요. [Game.cpp](SpaceInvaders-Extension/visual/Game.cpp) · [main.cpp](SpaceInvaders-Extension/visual/main.cpp)
- 플레이 중 `H`를 누르면 테스트용 피해가 적용돼요. `N`과 `Tab`은 연결된 함수의 본문이 비어 있어 상태를 바꾸지 않아요. [Game.cpp](SpaceInvaders-Extension/visual/Game.cpp)

## `main()` 흐름도

`SpaceInvaders-Extension`의 `main()`은 창을 초기화한 뒤 매 프레임 이벤트 처리, 게임 갱신, 화면 그리기를 반복해요.

```mermaid
flowchart TD
    Start([시작]) --> Init["난수 시드, 창, Game, Input, Clock 초기화"]
    Init --> Open{"창이 열려 있나?"}
    Open -- 아니오 --> End([return 0])
    Open -- 예 --> Event{"처리할 창 이벤트가 있나?"}
    Event -- 예 --> CloseEvent{"창 닫기 이벤트인가?"}
    CloseEvent -- 예 --> Close["창 닫기"]
    CloseEvent -- 아니오 --> Input["Input에 이벤트 전달"]
    Close --> Input
    Input --> Name{"이름 입력 중인가?"}
    Name -- 예 --> NameEvent["문자 입력, Backspace 삭제, Enter 저장, Esc 닫기"]
    Name -- 아니오 --> GameEvent["키 입력 처리 · Esc 닫기, R 재시작, H 테스트 피해, N·Tab 함수 호출"]
    NameEvent --> Event
    GameEvent --> Event
    Event -- 아니오 --> StillOpen{"창이 아직 열려 있나?"}
    StillOpen -- 아니오 --> End
    StillOpen -- 예 --> Update["경과 시간 dt를 최대 0.05초로 제한하고 game.update 호출"]
    Update --> Draw["배경, 적, 폭발, 탄환, 플레이어, HUD와 키 안내 그리기"]
    Draw --> Playing{"상태가 Playing인가?"}
    Playing -- 예 --> Display["완성된 프레임 표시"]
    Playing -- 아니오 --> Result["승리 또는 패배 메시지 그리기"]
    Result --> NameBox{"이름 입력 중인가?"}
    NameBox -- 예 --> DrawName["이름 입력 상자 그리기"]
    NameBox -- 아니오 --> DrawScores["재시작 안내와 순위표 그리기"]
    DrawName --> Display
    DrawScores --> Display
    Display --> Open
```

창이 닫히면 이벤트 루프 뒤에서 창 상태를 확인하고, 그 프레임의 갱신과 그리기를 건너뛰어요. [main.cpp](SpaceInvaders-Extension/visual/main.cpp)

`N`과 `Tab`에 연결된 `nextLevel()`과 `toggleAgent()`는 현재 본문이 비어 있어요. [Game.cpp](SpaceInvaders-Extension/visual/Game.cpp)

## 이벤트 처리 루프와 `Action`

```cpp
while (window.isOpen()) {
    // ---- 1. events --------------------------------------------------
    while (const auto event = window.pollEvent()) {
```

1. **`while (window.isOpen())`**  
   창이 열려 있으면 다음 프레임을 시작해요. 한 프레임에서는 이벤트를 처리하고, 게임을 갱신한 뒤, 화면을 그려요. 이벤트 처리 도중 창이 닫히면 `main()`은 창 상태를 다시 확인하고 갱신과 그리기 전에 반복문을 빠져나와요. [main.cpp](SpaceInvaders-Extension/visual/main.cpp#L37)
2. **`// ---- 1. events ...`**  
   이벤트 처리 구간을 표시하는 주석이에요.
3. **`while (const auto event = window.pollEvent())`**  
   `pollEvent()`는 대기 중인 이벤트를 하나 꺼내 `std::optional<sf::Event>`로 반환해요. `auto`는 반환값에서 타입을 추론하고, `const`는 받아 온 값을 바꾸지 못하게 해요. 이벤트가 들어 있으면 본문을 실행하고, 큐가 비어 있으면 안쪽 반복문을 끝내요. 본문에서 `*event`는 안에 들어 있는 실제 `sf::Event`를 가리켜요. [main.cpp](SpaceInvaders-Extension/visual/main.cpp#L39)

### `event`와 `Action`의 차이

| 구분 | 의미 | 예시 |
| --- | --- | --- |
| `event` | 창에서 **무슨 일이 일어났는지** 알려주는 SFML 데이터 | 왼쪽 키를 누름, 왼쪽 키를 뗌, 창 닫기 요청 |
| `Action` | **이번 프레임에 플레이어가 무엇을 하려는지** 담는 게임 데이터 | `move = -1`로 왼쪽 이동, `shoot = true`로 발사 요청 |

왼쪽 키를 여러 프레임 동안 누르면 다음과 같이 처리돼요.

- **누른 프레임**에는 `KeyPressed` 이벤트가 들어와요. `input.handleEvent(*event)`가 `leftHeld_ = true`로 기억해요.
- **계속 누르는 프레임**에는 새 `KeyPressed` 이벤트가 없어도 `leftHeld_`가 유지돼요. 오른쪽 이동 키를 누르고 있지 않다면 `input.currentAction()`은 매 프레임 `move = -1`인 `Action`을 만들어 `game.update()`에 전달해요.
- **뗀 프레임**에는 `KeyReleased` 이벤트가 들어와요. 다른 이동 키를 누르지 않았다면 이제 `move = 0`이에요. [Input.cpp](SpaceInvaders-Extension/visual/Input.cpp) · [Action.hpp](SpaceInvaders-Extension/visual/Action.hpp)

창 닫기 요청과 일반 플레이 중의 `R` 키 입력도 이벤트로 들어와요. 이 경우 `main()`이 직접 `window.close()`나 `game.restart()`를 호출해요. [main.cpp](SpaceInvaders-Extension/visual/main.cpp#L39)
