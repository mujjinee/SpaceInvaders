# R4 보스 소프트웨어 설계서

## 요구사항

### 과제 PDF에 명시된 요구사항

- **R4 보스 (6쪽)** — 매 세 번째 레벨에 보스가 등장한다. HP를 표시하고, HP가 절반이 되면 공격이 바뀐다. R4에는 R1이 필요하다.
- **R1 레벨 (5~6쪽)** — 편대를 전멸시키면 새 편대가 등장하는 다음 레벨로 넘어가며 편대가 빨라진다. 점수와 목숨을 유지하고 HUD에 레벨을 표시한다. N 키로 다음 레벨에 이동할 수 있어야 한다.

[과제 PDF](../term-project-part3-yourfeaturev1.pdf)

### R4R6에 적용한 동작 기준

| 항목 | 동작 |
| --- | --- |
| 게임 시작 | 레벨 1에서 사람 조작으로 시작한다. Tab으로 조작을 전환해도 R4의 레벨, 점수와 목숨이 유지된다. |
| 보스 등장 | 일반 레벨에는 기본 편대가 나오고, 레벨 3·6·9처럼 3의 배수 레벨에는 편대에 보스 한 마리만 들어간다. |
| 이동 | 보스도 편대 이동을 공유한다. 가로 경계에 도달하면 방향을 바꾸고 16픽셀 내려온다. |
| 기본 공격 | 최대 HP 12에서 시작한다. HP 7~12에서는 중앙에서 한 발을 쏘고 발사 간격은 1.0초다. |
| 강화 공격 | HP 1~6에서는 중앙과 좌우 38픽셀 지점에서 세 발을 쏘고 발사 간격은 0.55초다. 발사할 때 다음 간격을 정하므로, 이미 진행 중인 대기 시간은 절반 HP에 도달한 순간 즉시 줄어들지 않는다. |
| 격파와 레벨 진행 | 보스 HP가 0이 되면 200점을 얻는다. 정리 후 우주선이 살아 있으면 다음 레벨로 이동한다. 현재 구현에는 마지막 레벨 번호가 없다. |
| 화면 표시 | HUD에 현재 레벨을 표시한다. 살아 있는 보스의 위에는 HP 숫자와 막대를 그리며, 강화 공격 중에는 색도 바뀐다. |

## 소스 수정 범위와 과제 규칙

| 자료 | 파일 수정에 관한 안내 |
| --- | --- |
| [최종 확장 PDF 8쪽](../term-project-part3-yourfeaturev1.pdf#page=8) | 새 클래스는 `Extension.hpp`와 `Extension.cpp`에 둔다. 기능을 연결하기 위해 `Game.cpp`, `main.cpp` 등 기존 파일을 수정한다. 빌드 구성과 관련해 새 파일을 추가하지 말라고 안내한다. |
| [원본 확장 패키지 README](../SpaceInvaders-Extension/README.md#rules) | 기존 파일을 수정할 수 있다. 새 클래스와 함수는 `Extension.hpp`와 `Extension.cpp`에 두고, 변경 부분에 해당 기능 번호를 표시한다. |
| [이전 PA3·PA4 슬라이드 5쪽](../Term%20Project%20PA3_4%20(Slides).pdf#page=5) | 이전 과제 단계에서 제공된 코드에 읽기 전용 범위를 표시한다. 최종 확장 작업의 수정 범위는 최종 PDF와 확장 패키지 README를 따른다. |
| [카카오톡 한국어 안내](../SpaceInvaders-Extension_VisualStudio/KakaoTalk_Longtxt_20261202_2358_47_196.txt) · [영문 안내](../SpaceInvaders-Extension_VisualStudio/KakaoTalk_Longtxt_20261202_2359_02_536.txt) | 두 기능과 기능 간 의존 관계를 확인하도록 안내한다. 수정 금지 파일 목록은 없다. 첫 구현은 학생이 직접 작성하고 AI는 디버깅에 사용할 수 있다고 명시한다. |
| [카카오톡 제출 화면](../SpaceInvaders-Extension_VisualStudio/KakaoTalk_20261202_224114602.png) | 빌드 폴더를 제외한 소스와 필요한 프로젝트 파일을 제출하도록 안내한다. 코드 수정 범위는 따로 지정하지 않는다. |

### 현재 검증용 코드에 적용한 범위

- `BossEnemy`의 선언과 구현, R6의 `chooseAgentAction()`은 기존 `headers/Extension.hpp`와 `Extension.cpp`에 있다. 게임 루프, 이벤트, 그리기는 기존 `Game.cpp`, `Game.hpp`, `main.cpp`, `Draw.cpp`에 연결했다.
- `PA2.hpp`와 `PA2.cpp`는 편대가 보스의 실제 경계를 사용하도록 수정했다. `headers/common.hpp`와 `CMakeLists.txt`는 원본과 동일하고, 새 C++ 빌드 파일은 추가하지 않았다. 구현·설계 Markdown은 별도 설명 문서다.
- 변경 소스에는 기능 번호를 `/* R4 … */`, `/* R6 … */` 형태로 표시했다. 이 코드는 AI가 작성에 참여한 검증용 구현이므로, 제출용 첫 구현을 학생이 직접 작성하도록 한 규칙의 충족 사례로 볼 수 없다.

## 상태도

```mermaid
stateDiagram-v2
    state "일반 편대 레벨" as Fleet
    state "보스 기본 공격: HP 7~12" as Basic
    state "보스 강화 공격: HP 1~6" as Angry
    state "다음 레벨 생성" as Next
    state "패배" as Lost
    [*] --> Fleet: 게임 시작 후 레벨 1
    Fleet --> Next: 편대 전멸 및 플레이어 생존
    Basic --> Angry: 피격으로 HP 6 도달
    Angry --> Next: HP 0 및 플레이어 생존
    Fleet --> Next: N 및 플레이어 생존
    Basic --> Next: N 및 플레이어 생존
    Angry --> Next: N 및 플레이어 생존
    Next --> Basic: 새 레벨이 3의 배수
    Next --> Fleet: 그 외
    Fleet --> Lost: 목숨 소진 또는 남은 적의 아래쪽이 플레이어 높이에 도달
    Basic --> Lost: 목숨 소진 또는 살아 있는 보스가 플레이어 높이에 도달
    Angry --> Lost: 목숨 소진 또는 살아 있는 보스가 플레이어 높이에 도달
    Fleet --> Fleet: R로 레벨 1 재시작
    Basic --> Fleet: R로 레벨 1 재시작
    Angry --> Fleet: R로 레벨 1 재시작
    Lost --> Fleet: 이름 입력 중이 아닐 때 R
```

## 프레임 흐름도

### 입력 처리부터 승패 판정과 그리기까지

```mermaid
flowchart TD
    Start(["main(): Game 생성"]) --> Init["Session::Session()<br/>Fleet::build(FORMATION, FORMATION_ROWS)"]
    Init --> Events["window.pollEvent()와 Input::handleEvent()"]
    Events --> Key{"이름 입력 분기 이후<br/>어떤 키를 처리하나?"}
    Key -- N --> Skip["Game::nextLevel()"]
    Key -- R --> Reset["Game::restart()<br/>Session::reset() → 레벨 1 → Game::buildLevel()"]
    Key -- 그 외 --> Update
    Skip --> Update
    Reset --> Update
    Update["Game::update(input.currentAction(), dt)"] --> Alive{"session_.status() == Status::Playing?"}
    Alive -- 아니오 --> Cleanup["removeAllDead() 후 update 반환"]
    Alive -- 예 --> Player["Player::move()<br/>FireControl::update()와 tryShoot()"]
    Player --> Fleet["Fleet::setSpeed() → Fleet::update()<br/>Enemy::bounds()로 벽 확인, 반전 시 translate()로 하강"]
    Fleet --> Fire["Game::enemiesShoot()<br/>bounds(), shotCount(), fireInterval() 호출"]
    Fire --> MoveShots["Weapon::updateAll()로 양측 탄환 이동"]
    MoveShots --> Hit["cancelShots() → handlePlayerShots()<br/>findHit() → BossEnemy::hit()"]
    Hit --> Score["Session::addScore()<br/>피격 보호 시간 또는 handleEnemyShots() 처리"]
    Score --> Remove["Fleet::removeDead() → removeAllDead()"]
    Remove --> Clear{"fleet.count() == 0<br/>그리고 player.isAlive()?"}
    Clear -- 예 --> Next["Game::nextLevel()"]
    Clear -- 아니오 --> Status
    Next --> Status["Session::updateStatus()<br/>Fleet::lowestY()와 decideStatus()"]
    Status --> Over{"상태가 Playing인가?"}
    Over -- 아니오 --> Round["Game::roundOver()로 기록 순위 확인"]
    Over -- 예 --> Draw
    Round --> Draw
    Cleanup --> Draw["main(): drawFleet()<br/>타입 B이면 drawBoss()로 HP 표시"]
    Draw --> Hud["drawText()로 현재 레벨 표시"]
    Hud --> Display["window.display()"]
    Display --> Events
```

창을 닫으면 `main()`은 그 프레임의 갱신과 그리기를 건너뛴다. `Game::update()`는 상태를 검사하기 전에 기존 폭발을 먼저 갱신한다. [main.cpp](visual/main.cpp) · [Game.cpp](visual/Game.cpp)

### Game::nextLevel()과 Game::buildLevel()

```mermaid
flowchart TD
    Start(["Game::nextLevel()"]) --> Can{"Playing 상태이고 목숨이 남아 있나?"}
    Can -- 아니오 --> Return(["반환"])
    Can -- 예 --> Increment["++level_"]
    Increment --> Build["Game::buildLevel()<br/>레벨 기본 속도 계산"]
    Build --> Boss{"level_ % 3 == 0?"}
    Boss -- 예 --> Empty["Fleet::build(FORMATION, 0)으로<br/>편대를 비우고 방향 초기화"]
    Empty --> Add["make_unique&lt;BossEnemy&gt;()로<br/>편대에 보스 한 마리 추가"]
    Boss -- 아니오 --> Normal["Fleet::build(FORMATION, FORMATION_ROWS)"]
    Add --> Speed
    Normal --> Speed["startingEnemies_ 기록 → Fleet::setSpeed()"]
    Speed --> Reset["nextLevel() 복귀 후 탄환, 폭발 및<br/>발사·피격 타이머 초기화"]
    Reset --> Return
```

`Game::enemiesShoot()`는 발사 타이머가 끝났을 때 발사자의 가상 함수를 호출한다. `BossEnemy::shotCount()`가 3이면 중앙 탄환에 양옆 탄환을 추가하고, `BossEnemy::fireInterval()`의 반환값을 다음 발사 간격으로 저장한다. [Game.cpp](visual/Game.cpp) · [Extension.hpp](headers/Extension.hpp)

## 설계 포인트

- `BossEnemy`는 `Enemy`를 상속한다. `Fleet`과 충돌 코드는 `Enemy`의 가상 함수를 통해 보스의 실제 크기와 피격 동작을 사용한다. 일반 레벨과 보스 레벨이 같은 이동·충돌 순서를 공유한다. [Extension.hpp](headers/Extension.hpp) · [PA2.cpp](PA2.cpp) · [PA3.cpp](PA3.cpp)
- `Session`은 `Fleet`을 멤버로 갖고, 편대의 `vector<unique_ptr<Enemy>>`가 보스를 소유한다. 파괴된 적을 벡터에서 지울 때 가상 소멸자를 통해 보스 객체도 정리된다. [PA4.hpp](headers/PA4.hpp) · [PA2.hpp](headers/PA2.hpp)

## 예외 상황

| 상황 | 동작 |
| --- | --- |
| HP가 정확히 6이 됨 | 강화 상태로 바뀐다. 이후 발사부터 세 발을 쏜다. |
| 보스에 탄환 여러 개가 같은 프레임에 겹침 | HP가 0이면 보스가 비활성화된다. 이후 탄환은 죽은 적을 대상으로 선택하지 않아 점수를 중복 지급하지 않는다. |
| 마지막 목숨 소진과 보스 격파가 같은 프레임에 발생 | 다음 레벨 조건에 플레이어 생존이 필요하므로 패배한다. |
| N으로 보스 레벨 건너뜀 | 점수와 목숨을 유지하되 격파 점수는 얻지 않는다. 이전 탄환과 타이머는 초기화된다. |

코드 인용과 C++ 문법 설명은 [R4 구현 코드 문서](R4구현코드.md)에 있다.
