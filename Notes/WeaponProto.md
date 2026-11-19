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
