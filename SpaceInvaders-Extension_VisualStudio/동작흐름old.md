# Space Invaders W13 동작 흐름

프로그램은 `visual/main.cpp`에서 시작해 **입력 처리 → 게임 상태 갱신 → 화면 표시**를 반복한다. `Game`이 각 과제의 함수를 호출하고, `Session`이 현재 라운드의 플레이어, 발사 타이머, 양쪽 무기, 적 편대, 점수와 승패 상태를 관리한다.

## 1. 시작부터 화면 표시까지

```mermaid
flowchart TD
    A["main: SFML 창 열기, 최대 60 FPS 설정"] --> B["Game 생성: Session이 적 편대 배치<br/>최고 점수 파일 읽기, PA 상태 표시 준비"]
    B --> C["창 이벤트 읽기"]
    C --> D{"창이 열려 있는가?"}
    D -->|아니오| E["프로그램 종료"]
    D -->|예| F["프레임 간격 dt 계산<br/>최대 0.05초"]
    F --> G["Input.currentAction으로 이동 방향과 발사 여부 확인"]
    G --> H["Game.update로 게임 상태 갱신"]
    H --> I["배경, 적 편대, 폭발, 투사체, 플레이어, HUD 그리기"]
    I --> J["라운드가 끝났으면 승패 메시지와 이름 입력창 또는 순위표 그리기"]
    J --> K["window.display로 화면 표시"]
    K --> C
```

| 입력 | 처리 |
| --- | --- |
| 왼쪽·오른쪽 화살표 또는 A·D | `Input`이 누르고 있는 방향을 기억한다. 양쪽을 누르면 이동 방향은 0이다. |
| Space | 누르고 있는 동안 발사를 요청한다. 실제 발사 간격은 `FireControl`이 제어한다. |
| H | 진행 중인 라운드에서 목숨 1개를 줄인다. |
| R | 라운드를 초기화한다. 이름 입력 중에는 문자로 입력된다. |
| Esc 또는 창 닫기 | 게임을 종료한다. |

## 2. 한 프레임에서 게임 상태가 갱신되는 순서

```mermaid
flowchart TD
    A["Game.update"] --> B["기존 폭발의 남은 시간 감소 · PA3"]
    B --> C{"현재 상태가 Playing인가?"}
    C -->|아니오| D["수명이 끝난 투사체와 폭발 정리 후 반환 · PA3"]
    C -->|예| E["플레이어 이동, 발사 대기 시간 갱신<br/>조건이 맞으면 플레이어 발사 · PA1"]
    E --> F["남은 적 수에 맞춰 편대 속도 설정 후 이동 · PA2"]
    F --> G["적 발사 시간이 되면 무작위 적이 발사 · PA1과 PA2"]
    G --> H["양쪽 투사체 이동과 화면 밖 판정 · PA1"]
    H --> I["서로 부딪힌 투사체 제거 · PA3"]
    I --> J["플레이어 탄과 적의 충돌 처리<br/>적 처치 시 폭발 생성과 점수 추가 · PA3과 PA4"]
    J --> K{"플레이어가 피격 후 깜빡이는 중인가?"}
    K -->|예| L["깜빡임 타이머 감소"]
    K -->|아니오| M["적 탄이 맞으면 목숨 감소<br/>깜빡임 타이머 시작 · PA3"]
    L --> N["죽은 적, 투사체, 폭발 정리 · PA2와 PA3"]
    M --> N
    N --> O["Session.updateStatus로 승패 판정 · PA4"]
    O --> P{"라운드가 끝났는가?"}
    P -->|아니오| Q["화면 그리기로 돌아감"]
    P -->|예| R["roundOver로 최고 점수 순위 확인"]
    R --> Q
    D --> Q
```

- 충돌은 두 사각형이 실제로 겹칠 때만 발생한다. 플레이어 탄 한 발은 편대 순서상 처음으로 겹친 살아 있는 적에게 명중한다. 장갑 적은 장갑만 깨졌을 때는 살아 있고, 처치됐을 때 점수와 폭발이 생긴다.
- 탄끼리 상쇄하는 처리가 먼저 실행된다. 상쇄된 탄은 같은 프레임에 적이나 플레이어에게 맞지 않는다.
- 정리가 끝난 뒤 남은 적 수로 승패를 판정한다. 라운드 종료 후에도 폭발의 남은 시간은 계속 줄어든다.

## 3. 승패 판정, 점수 기록, 재시작

```mermaid
flowchart TD
    A["Session.updateStatus"] --> B{"목숨이 0 이하이거나<br/>남은 적 편대가 플레이어 높이에 도달했는가?"}
    B -->|예| C["Lost · GAME OVER"]
    B -->|아니오| D{"남은 적이 0명인가?"}
    D -->|아니오| E["Playing 유지"]
    D -->|예| F["Won · YOU WIN"]
    C --> G{"점수가 양수이고 상위 5위 안인가?"}
    F --> G
    G -->|아니오| H["순위표 표시"]
    G -->|예| I["이름 입력 · 영문 또는 숫자 최대 3자"]
    I -->|Enter| J["빈 이름은 YOU로 저장<br/>점수 내림차순으로 상위 5개 유지"]
    J --> K["highscores.txt에 기록"]
    K --> H
    H -->|R| L["Session.reset과 Game.restart<br/>목숨 3개, 점수 0점, 새 적 편대와 발사 타이머"]
    L --> E
```

처음 목숨이 3개인 상태에서 **H를 세 번** 누르면 목숨이 0이 되고, 다음 상태 갱신에서 `GAME OVER`가 표시된다. 이름 입력창이 열렸다면 **Enter**로 확정한 뒤 **R**을 누르면 새 라운드가 시작된다. 실제 코드의 `R`은 이름 입력 중이 아니면 진행 중에도 라운드를 초기화한다.

## 코드에서 따라갈 위치

| 파일 | 먼저 볼 함수와 역할 |
| --- | --- |
| [visual/main.cpp](visual/main.cpp) | `main`에서 입력, 상태 갱신, 그리기를 반복한다. |
| [visual/Input.cpp](visual/Input.cpp) | `handleEvent`와 `currentAction`이 키 입력을 이동과 발사 동작으로 바꾼다. |
| [visual/Game.cpp](visual/Game.cpp) | `update`가 PA1~PA4를 실행하고, `roundOver`, `confirmName`, `restart`가 라운드 종료 이후를 처리한다. |
| [PA1.cpp](PA1.cpp) | `Player`, `Projectile`, `FireControl`, `Weapon`이 이동, 목숨, 발사 간격과 투사체를 관리한다. |
| [PA2.cpp](PA2.cpp) | `Enemy` 계열과 `Fleet`이 적의 종류별 피격과 편대 배치, 이동, 정리를 처리한다. |
| [PA3.cpp](PA3.cpp) | `overlaps`, `handlePlayerShots`, `handleEnemyShots`, `removeAllDead`가 충돌과 폭발, 정리를 처리한다. |
| [PA4.cpp](PA4.cpp) | `decideStatus`, `Session`, `HighScores`가 승패, 초기화, 순위표 파일을 관리한다. |

