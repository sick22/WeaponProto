# AWeapon

> `UStaticMeshComponent`, `USceneComponent`를 통해 Mesh와 MuzzlePoint 생성.

---

## `AWeapon()`

### 목적

> 생성자

---

## `virtual void BeginPlay() override`

### 목적

> 생명주기 함수

### 구현

 >`CurrentAmmo`의 초기화

---

## `void StartFire()`

### 목적

> `Fire()`에 앞서 컨디션 체크

### 구현

```
IsTimerActive()로 단발광클에 대한 디버깅
```

---

## `void Fire()`

### 목적

> 실제 총이 발사되고 `LineTrace` 실행, `SetTimer()`를 통한 딜레이 구현, UI를 위한 델리게이트

### 구현

```
.Braodcast(), LineTrace(), .SetTimer(),
```

---

## `void StopFire()`

### 목적

> `Fire()` 강제 종료

### 구현

```
WeaponState 컨디션 체크
```

---

## `void Reload()`

### 목적

> 재장전을 위한 컨디션 체크, `SetTimer()`를 통한 딜레이 구현, UI를 위한 델리게이트
### 구현

```
.Broadcast(), SetTimer()
```
---

## `void FinishReload()`

### 목적

> 재장전 완료와 장전 캔슬 디버깅을 위함. 
### 구현

```
FMath::Min(), .Broadcast()
```

---

## `void LineTrace()`

### 목적

 > 총알 궤적을 구현. `HitInterface`를 통해 상호작용

### 구현

> 1차 라인트레이싱만 할 경우에 카메라와 총구의 축이 달라 가까이 있는 적을 타격하지 못하게 됨. 
> 그래서 카메라 위치에서 에임까지 트레이싱을 하여 중간에 Hit 하는 `Actor`가 존재하면 
> 2차 라인트레이싱의 목표지점으로 잡는 것

```
GetWorld()->LineTraceSingleByChannel(), HitInterface->Hit()
```
---

## `BroadcastAmmoChanged()` & `BroadcastStateChanged()` (`OnAmmoChanged`, `OnReload`)

### 목적

> UI 업데이트가 필요할 경우 이용하는 델리게이트 인라인 함수.

### 구현

