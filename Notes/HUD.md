# HUD (`UWeaponWidget`)

---

## `UPROPERTY(meta = (BindWidget))` (`CurrentAmmoText`, `ReserveAmmoText`, `ReloadingText`)

### 목적

> 화면에 표현될 Text를 파인딩

---

## `void OnAmmoChanged(int32 CurrentAmmo, int32 ReserveAmmo)`

### 목적

> 델리게이트를 수신하여 총알 UI 실시간 업데이트

### 구현

```
SetText()
```

---

## `void OnReloading(EWeaponState WeaponState)`

### 목적

> 델리게이트를 수신하여 재장전 UI 실시간 업데이트

### 구현

```
SetVisibility()
```