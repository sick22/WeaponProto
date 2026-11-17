
## void SpawnWeapon()

#### 목적 
	게임 시작 후 월드에 무기 스폰 후 Socket에 부착. 

#### 구현
GetWorld()->SpawnActor()를 통하여 구현. 
	```SpawnActor<Aweapon>(WeaponClass, SpawnParams);```

```TSubclassOf<AWeapon> WeaponClass; ``` 선언하여 하드코딩 방지. 
	cpp가 모르는 BP_Weapon과의 연결을 위함.  
	(WeaponClass가 없이 AWeapon 로 SpawnActor을 하면 BP의 세부사항이 없기에 새로운 생짜 AWeapon 이 생성됨. )

생성된 WeaponClass 타입의 AWeapon은 CurrentWeapon에 저장되어 부착시킴.
CurrentWeapon은 하드캐스팅 방지와 함수를 실행하는 리모컨 역할을 할 예정. 

## SetupInputComponent()

### 목적
	무기에서 이용할 input Action들 바인딩.
