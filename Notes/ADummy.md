# ADummy & ABarrel

---

# 1. ADummy

## `ADummy()`

### 목적

> 장난감 
> 
---

## `virtual void Hit(const FDamageInfo& DamageInfo) override`

### 목적


### 구현


---

# 2. ABarrel

## `ABarrel()`

### 목적

> 광역 공격과 딜레이를 구현한 장난감

---

## `virtual void Hit(const FDamageInfo& DamageInfo) override`

### 목적

> 폭발 임계를 넘었는지, 딜레이 구현

### 구현

```
SetTimer(), Boom()
```


---

## `void Boom(const FDamageInfo& DamageInfo)`

### 목적

> 실제 폭발 함수

### 구현

```
GetWorld()->OverlapMultiByChannel(), HitInterface->Hit(), Destroy()
```
