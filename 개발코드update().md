# `Game::update()` 상태도와 흐름도

`main()`은 한 프레임의 창 이벤트를 처리한 뒤 `game.update(input.currentAction(), dt)`를 호출해요. `Action`에는 이동 방향과 발사 요청이 들어 있고, `dt`는 이전 프레임부터 지난 시간이에요. `main()`은 `dt`의 상한을 0.05초로 제한해요. [main.cpp](SpaceInvaders-Extension/visual/main.cpp#L63)

## 1. `Game::update()`에서의 라운드 상태도

`Session`은 라운드의 상태를 `Playing`, `Won`, `Lost` 중 하나로 저장해요. `Playing`에서는 프레임 처리 마지막에 승패를 판정해요. [PA4.hpp](SpaceInvaders-Extension/headers/PA4.hpp#L23) · [PA4.cpp](SpaceInvaders-Extension/PA4.cpp#L6)

```mermaid
stateDiagram-v2
    state "플레이 중 (Playing)" as Playing
    state "승리 (Won)" as Won
    state "패배 (Lost)" as Lost

    [*] --> Playing: 라운드 초기 상태
    Playing --> Lost: update / 목숨이 0 이하 또는 남은 적이 플레이어 높이에 도달
    Playing --> Won: update / 목숨이 남아 있고 남은 적이 0
    Playing --> Playing: update / 목숨이 남아 있고 적이 남아 있으며 lowestY()가 PLAYER_Y 미만
    Won --> Won: update / 폭발 갱신과 정리
    Lost --> Lost: update / 폭발 갱신과 정리
```

- **승패 판정 순서**는 목숨 → 적의 도달 여부 → 남은 적 수예요. 마지막 적이 제거된 프레임에 목숨도 0이 되면 `Lost`가 돼요. [PA4.cpp](SpaceInvaders-Extension/PA4.cpp#L6)
- **승리 또는 패배로 바뀐 프레임**에는 `roundOver()`가 기록 순위를 확인해요. 점수가 0보다 크고 상위 5위에 들면 이름 입력을 시작해요. 이름을 확정한 뒤에도 라운드 상태는 그대로 유지돼요. [Game.cpp](SpaceInvaders-Extension/visual/Game.cpp#L126)
- **재시작**은 `main()`의 R 키 처리에서 `Game::restart()`가 수행해요. 이름 입력이 끝난 뒤 R을 누르면 세션이 `Playing`으로 돌아가요. 위 상태도의 화살표는 라운드 초기 상태와 `update()` 호출에 따른 상태를 보여줘요. [main.cpp](SpaceInvaders-Extension/visual/main.cpp#L55) · [Game.cpp](SpaceInvaders-Extension/visual/Game.cpp#L154)

## 2. 흐름도

### 프레임 진입부터 탄환 이동까지

```mermaid
flowchart TD
    Start(["update(action, dt) 호출"]) --> Explosion["각 폭발에 explosion.update(dt) 호출"]
    Explosion --> Playing{"현재 상태가 Playing인가?"}
    Playing -- 아니오 --> EndClean["비활성 탄환과 끝난 폭발 정리"]
    EndClean --> EarlyExit(["즉시 반환"])
    Playing -- 예 --> Refs["플레이어, 적 편대, 양측 탄환에 대한 참조 가져오기"]
    Refs --> Move["// 1. Move the ship.<br/>action.move와 dt로 플레이어 이동"]
    Move --> Cooldown["// 2. Shoot: the cooldown timer decides if a new shot is allowed.<br/>플레이어 발사 대기 시간 갱신"]
    Cooldown --> FireRequest{"action.shoot가 true인가?"}
    FireRequest -- 예 --> CanFire{"tryShoot()가 발사를 허용하는가?"}
    FireRequest -- 아니오 --> FleetSpeed
    CanFire -- 아니오 --> FleetSpeed
    CanFire -- 예 --> PlayerFire["플레이어 중앙 위에서 위쪽으로 발사"]
    PlayerFire --> FleetSpeed["// 3. Move the fleet; the fewer enemies, the faster it goes.<br/>적 편대 속도 설정<br/>FLEET_SPEED + (36 - fleet.count()) × SPEED_UP_PER_KILL"]
    FleetSpeed --> MoveFleet["fleet.update(dt)로 적 편대 이동"]
    MoveFleet --> Timer["// 4. Now and then a random enemy shoots.<br/>enemiesShoot(dt)에서 적 발사 타이머 감소"]
    Timer --> EnemyWait{"타이머가 0보다 크거나 남은 적이 0인가?"}
    EnemyWait -- 예 --> MoveShots
    EnemyWait -- 아니오 --> EnemyFire["타이머 초기화<br/>무작위 적의 아래쪽 중앙에서 아래로 발사"]
    EnemyFire --> MoveShots["// 5. Move every shot.<br/>플레이어 탄환과 적 탄환 모두 이동"]
    MoveShots --> Continue(["충돌 처리로 이어짐"])
```

발사와 탄환 이동이 이 순서로 실행되므로, 새로 생성된 탄환도 같은 프레임에 이동하고 이어지는 충돌 검사에 들어가요. 승리나 패배 상태로 들어온 호출에서는 폭발 갱신과 정리 후 즉시 반환해요. [Game.cpp](SpaceInvaders-Extension/visual/Game.cpp#L53) · [Game.cpp](SpaceInvaders-Extension/visual/Game.cpp#L114)

### 충돌 처리부터 반환까지

```mermaid
flowchart TD
    Continue(["탄환 이동 완료"]) --> Cancel["// 6. Collisions.<br/>cancelShots로 양측 탄환끼리의 충돌 처리"]
    Cancel --> HitEnemy["handlePlayerShots로 적 피격 처리"]
    HitEnemy --> Score["반환된 점수를 세션에 더하기"]
    Score --> Invincible{"hitFlash_가 0보다 큰가?"}
    Invincible -- 예 --> Tick["hitFlash_에서 dt 빼기"]
    Invincible -- 아니오 --> HitPlayer{"handleEnemyShots가 플레이어 피격을 보고했나?"}
    HitPlayer -- 예 --> Flash["hitFlash_를 HIT_FLASH_TIME (1초)로 설정"]
    Tick --> RemoveFleet
    HitPlayer -- 아니오 --> RemoveFleet
    Flash --> RemoveFleet["// 7. Clean up: destroyed enemies (PA2), dead shots and explosions (PA3).<br/>fleet.removeDead()로 파괴된 적 제거"]
    RemoveFleet --> Clean["비활성 탄환과 끝난 폭발 정리"]
    Clean --> Lives{"// 8. Has the round been won or lost?<br/>목숨이 0 이하인가?"}
    Lives -- 예 --> Lost["상태를 Lost로 설정"]
    Lives -- 아니오 --> Reached{"남은 적이 있고<br/>fleet.lowestY()가 PLAYER_Y 이상인가?"}
    Reached -- 예 --> Lost
    Reached -- 아니오 --> Empty{"남은 적이 0인가?"}
    Empty -- 예 --> Won["상태를 Won으로 설정"]
    Empty -- 아니오 --> Playing["상태를 Playing으로 유지"]
    Lost --> Rank
    Won --> Rank["roundOver()에서 현재 점수의 기록 순위 계산"]
    Rank --> Qualify{"순위가 0보다 크고 점수가 0보다 큰가?"}
    Qualify -- 예 --> Name["enteringName_을 true로 설정하고 이름 비우기"]
    Qualify -- 아니오 --> End
    Name --> End(["update 반환"])
    Playing --> End
```

- 양측 탄환끼리의 충돌을 먼저 처리한 다음 적 피격과 점수를 계산하고, 그 뒤에 플레이어 피격을 검사해요. `hitFlash_`가 양수인 프레임에는 타이머만 줄여요. 이때 타이머가 0 이하가 되어도 플레이어 피격 검사는 다음 호출에서 재개돼요. [Game.cpp](SpaceInvaders-Extension/visual/Game.cpp#L93)
- 승패 판정은 파괴된 적을 정리한 뒤 실행돼요. 따라서 그 프레임에 제거된 적까지 반영한 편대 수로 승리를 판정해요. [Game.cpp](SpaceInvaders-Extension/visual/Game.cpp#L103) · [PA4.cpp](SpaceInvaders-Extension/PA4.cpp#L25)
