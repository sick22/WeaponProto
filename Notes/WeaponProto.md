# WeaponProto

> **목표** : UE5 공식 문서와 헤더파일만을 이용하여 단방향 의존성을 가진 총기 구현.
> **규칙** : Tick 대신 FTimer 이용, 하드코딩 하드캐스팅 하지 않기 ( 가장 중요하며 어려움 ), Delegate, Interface 적극 사용.

---

## Weapon

- **목표** : `AActor` 이고 `AWeapon*` 으로 월드에 스폰하여 Character에게 부착.

```mermaid
flowchart TD
    Char["AWeaponProtoCharacter\n(이동/시점 입력만 담당)"] -->|"입력 위임"| Comp["UCombatComponent\n(무기 스폰 & HUD 중재자)"]
    Comp -->|"명령 전달 (StartFire/Reload)"| Weapon["AWeapon\n(탄약/타이머/이중 라인트레이스)"]
    Comp -->|"생성 및 델리게이트 바인딩"| Widget["UWeaponWidget\n(BindWidget 기반 전광판)"]
    Weapon -.->|"Broadcast (UI를 전혀 모름!)"| Widget
    Weapon -->|"Cast<IHitInterface>"| Interface["IHitInterface + FDamageInfo\n(공통 피격 규격)"]
    Barrel["ABarrel\n(시차 범위 폭발 & Destroy)"] -->|"구현 및 주변 전파"| Interface
    Dummy["ADummy\n(단일 피격 타겟)"] -->|"구현"| Interface
```

---

## 클래스별 노트

- [[Character]]
- [[UCombatComponent]]
- [[AWeapon]]
- [[HUD]]
- [[IHitInterface]]
- [[ADummy]]

---

포인터 정리해줘야 하는 경우. 

AController 
리스폰이 이뤄지고 몸을 옮겨다니는 AController는 다른 클래스에서 캐싱해온 클래스들 `OnUnPossess`에서 꼭 델리게이트 해제 후 `= nullptr` (멤버 변수에 캐싱 클래스를 선언할 때는 TWeakObjectPtr 이용. )
Controller 생성자에서 생성된 것들은 건들면 큰일 ( 컨트롤러와 수명 동일 )

APawn
컨트롤러가 떠나도 월드에 남아있고 재빙의 가능성이 있는 것들은 OnPossess에서 생성, 연결 한 것들을 관리함. (참조, HUD)

AActor, AActorComponent
컨트롤러가 떠난 뒤 사라지는 애들은 부착된 외부 액터와 Widget (`SpawnActor`, `AddToViewport`) EndPlay에서 소멸시키기. 
외부 객체에 바인딩한 구독들 정리하기. (방송국의 수명 따져보기)
타이머 정리하기