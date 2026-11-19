# IHitInterface

> 피격 가능한 액터들을 하드캐스팅 없이 단일 규격으로 처리하기 위한 인터페이스.

---

## `struct FDamageInfo`

### 목적

> `Hit()` 함수의 다양한 파라미터를 수용하기 위한 구조체

---

## `virtual void Hit(const FDamageInfo& DamageInfo) = 0`

### 목적

> 상호작용한 피격 액터에게 다양한 파라미터를 넘겨주는 함수
