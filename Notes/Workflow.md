# 5-A 데이터 주도 웨이브 시스템

GameMode에서 WaveSubsystem의 웨이브 시작 

웨이브 시작 시 WaveData의 정보를 통해 스폰해야하는 적의 수와 스폰 딜레이, 웨이브 수, 웨이브 딜레이 저장
> WaveData는 BP가 생성되어있는 GameMode에서 넘겨주는 게 좋을 듯
> 웨이브 수는 전체 웨이브 수에 차감? 아니면 1에서부터 조건식으로 판단? 
> 전체 웨이브 수는 GameState 에 저장 WaveSubsystem에서 다음 Wave 없으면 게임 승리 전달?? GameMode에서 웨이브 클리어 시 판단?(이게 맞을듯)

AEnemySpawnPoint의 BeginPlay 시점에서 WaveSubsystem에 등록 
> TArray 선언 해야 할 듯

~~웨이브 시작 함수에서 딜레이 준 다음 EnemySpawn 함수 실행 ~~

다음 웨이브 함수에서 Timer를 통해 Spawn. 
> 다음 웨이브가 존재하는지 체크. 

Wave 클리어 시 다음 웨이브로 진행 
> GameMode에서 판별할지 WaveSubsystem에서 진행할지? WaveSubsystem에서 진행할 시 패배 시 컨트롤 하려면 세부적인 전달이 또 필요할 듯 GameMode에서 해보는 걸로

웨이브 클리어 조건
> 목숨을 잃지 않고 모든 적 소탕. (필드에 적이 없을 때 전부 스폰 됐는지 확인이 필요)

패배 조건
> 목숨 다 잃었을 때 (웨이브를 다시 시작할 건지 처음부터 시작할 건지? 추후에 두 가지 전부 버튼으로 만들면 좋을 듯 )




필요 함수
WaveSubsystem 
- 웨이브 시작
~~- WaveData 받기 / 인자로 받을지 WeakPtr로 할지 고민 ->~~ 웨이브 시작 함수에서 인자로
- EnemySpawnPoint 등록 / 등록 해제 필요? 사망 후 재시작 시 어떻게 생명 주기 이뤄지는지 봐야할듯? 
- EnemySpawn 함수
- 다음 웨이브 시작

GameMode
웨이브 시작
적이 전부 죽으면 다음 웨이브 호출
플레이어 목숨이 끝나면 종료. 
모든 웨이브 클리어시 승리 후 종료

패배 조건은 건들일 필요 없음. 

현재 승리 조건 : EnemiesCount 0이면 승리. 
웨이브 승리로 변경 후 모든 웨이브 클리어 시 종료 함수 추가.
> 한 웨이브를 끝냈을 때 레벨 리셋? 같은 자리에서 이어서 시작? -> 이어서가 좋을 듯

웨이브 클리어 조건 변수
월드에 남은 적이 0 이 아닌 처치한 적이 적의 수와 같을 때?

-----------------------

수정. WaveSubsystem은 스폰만 담당. 
Wave 체크나 다른 것들은 GameMode가 담당하도록 리펙토링.

지금 실수 : 주체는 GameMode 이고 말그대로 Subsystem은 Subsystem인데 Subsystem부터, 위주로 구현한 것. 

GameMode
InitGameState()
최대 웨이브, 현재 웨이브, 최대 적 수, 처치한 적 수,  플레이어 목숨 GameState에 설정
> 최대 수만큼 스폰이 안됐을 때 엣지 케이스 주의

StartPlay()
Subsystem의 시작 시퀀스 함수 실행. 후 타이머로 웨이브 실행 함수 실행

웨이브 실행 함수
현재 웨이브 체크, GameState 업데이트, Subsystem의 웨이브 실행 호출(FWaveInfo 넘겨줄 것)

OnEnemiesDied에서 DeadEnemies 하나 씩 증가.
MaxEnemies == DeadEnemies 웨이브 클리어. 

웨이브 클리어 함수
클리어 시 DeadEnemies, 현재 웨이브, MaxEnemies 초기화. 
마지막 웨이브 일 시 MatchState Victory

WaveSubsystem
시작 시퀀스에서 스폰해야하는 적 수 ? 필요한가? 

웨이브 실행 함수에서 적 스폰
