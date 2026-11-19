# UCombatComponent

> 전투에 관련된 기능 `AWeapon` 과 다른 Actor의 연결을 도움.

---

## `virtual void BeginPlay() override`

### 목적

> 생명주기 함수
### 구현

SpawnWeapon() 후 SetHUD()를 실행 함으로써 WeaponWidget에 대한 순서 확립

```
if (OwningCharacter = Cast<ACharacter>(GetOwner()))
{
	SpawnWeapon();
	SetupHUD();
}
```

---

## `void SpawnWeapon()`

### 목적
게임 시작 후 월드에 무기 스폰 후 Socket에 부착.

### 구현
`GetWorld()->SpawnActor()`를 통하여 구현.
```
SpawnActor<AWeapon>(WeaponClass, SpawnParams);
```

`TSubclassOf<AWeapon> WeaponClass;` 선언하여 하드코딩 방지.
- cpp가 모르는 `BP_Weapon`과의 연결을 위함.
- (`WeaponClass`가 없이 `AWeapon` 로 `SpawnActor`을 하면 BP의 세부사항이 없기에 새로운 생짜 `AWeapon` 이 생성됨.)

생성된 `WeaponClass` 타입의 `AWeapon`은 `CurrentWeapon`에 저장되어 부착시킴.
`CurrentWeapon`은 하드캐스팅 방지와 함수를 실행하는 리모컨 역할을 할 예정.

---

## `void SetupInputComponent(UEnhancedInputComponent* EnhancedInput)`

### 목적
무기에서 이용할 input Action들 바인딩.

### 구현


---

## `void SetupHUD()`

### 목적

> AWeapon에 대한 UI를 위해 UWeaponWidget과 AWeapon 를 연결함. `Delegate`를 통해 단방향 의존성으로 UI 업데이트를 진행함.
### 구현

```
CreateWidget<>(), AddToViewport(), .AddDynamic() 
```
---

## `void StartFire()` / `void StopFire()` / `void Reload()`

### 목적

> `Controller`의 Input을 `AWeapon`에게 전달


