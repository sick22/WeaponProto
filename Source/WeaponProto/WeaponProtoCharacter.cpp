// Copyright Epic Games, Inc. All Rights Reserved.

#include "WeaponProtoCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Component/CombatComponent.h"
#include "Component/HealthComponent.h"
#include "UI/HealthWidget.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Perception/AIPerceptionSystem.h"
#include "WeaponProto.h"

AWeaponProtoCharacter::AWeaponProtoCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	Combat = CreateDefaultSubobject<UCombatComponent>(TEXT("Combat"));
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AWeaponProtoCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(HealthComponent))
	{
		HealthComponent->OnDeath.AddUniqueDynamic(this, &ThisClass::Death);
	}
}

void AWeaponProtoCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{

	Super::EndPlay(EndPlayReason);
}

void AWeaponProtoCharacter::PossessedBy(AController * NewController)
{
	Super::PossessedBy(NewController);

	if (!IsPlayerControlled()) return;
	SetupHUD();
}

void AWeaponProtoCharacter::UnPossessed()
{
	ClearHUD();

	Super::UnPossessed();
}

void AWeaponProtoCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AWeaponProtoCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AWeaponProtoCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AWeaponProtoCharacter::Look);
	
		if (Combat)
		{
			Combat->SetupInputComponent(EnhancedInputComponent);
		}
	}
	else
	{
		UE_LOG(LogWeaponProto, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AWeaponProtoCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AWeaponProtoCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AWeaponProtoCharacter::Hit(const FDamageInfo& DamageInfo)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("HIT!!!!!"));
	}

	if (!IsValid(HealthComponent)) return;
	
	HealthComponent->ApplyDamage(DamageInfo);
}

void AWeaponProtoCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AWeaponProtoCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AWeaponProtoCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AWeaponProtoCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void AWeaponProtoCharacter::SetupHUD()
{
	if (!IsValid(HUDHealthWidgetClass) || !IsValid(HealthComponent)) return;
	if (IsValid(HealthWidget)) return;
	HealthWidget = CreateWidget<UHealthWidget>(GetWorld() , HUDHealthWidgetClass);
	if(!IsValid(HealthWidget)) return;
	HealthWidget->AddToViewport();
	HealthComponent->OnHealthChanged.AddUniqueDynamic(HealthWidget, &UHealthWidget::OnHealthChanged);
}

void AWeaponProtoCharacter::ClearHUD()
{
	if (!IsValid(HealthWidget) || !IsValid(HealthComponent)) return;
	HealthComponent->OnHealthChanged.RemoveDynamic(HealthWidget, &UHealthWidget::OnHealthChanged);
	HealthWidget->RemoveFromParent();
	HealthWidget = nullptr;

}

void AWeaponProtoCharacter::Death(const FDamageInfo& DamageInfo)
{
	if (IsValid(Combat)) Combat->StopFire();
	UAIPerceptionSystem::GetCurrent(GetWorld())->UnregisterSource(*this);
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
	GetMesh()->SetSimulatePhysics(true);

}
