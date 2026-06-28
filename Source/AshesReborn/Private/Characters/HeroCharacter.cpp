// From 1ABlades.


#include "Characters/HeroCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "Components/Input/AshesRebornInputComponent.h"
#include "AshesRebornGameplayTag.h"
#include "AbilitySystem/ARAbilitySystemComponent.h"
#include "DataAssets/StartUpData/DataAsset_HeroStartUpData.h"
#include "Components/Combat/HeroCombatComponent.h"
#include "Components/UI/HeroUIComponent.h"


AHeroCharacter::AHeroCharacter()
{
	//初始化角色胶囊碰撞与角色旋转
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);		
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	//创建弹簧臂并设置长度旋转
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 200.f;
	CameraBoom->SocketOffset = FVector(0.f, 55.f, 65.f);
	CameraBoom->bUsePawnControlRotation = true;

	//创建相机并配置
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);		//相机挂载到弹簧臂末端
	FollowCamera->bUsePawnControlRotation = false;									//相机视角不随弹簧臂旋转

	GetCharacterMovement()->bOrientRotationToMovement = true;			//角色朝向是否跟随移动方向
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);	//角色转向速度
	GetCharacterMovement()->MaxWalkSpeed = 400.f;						//角色步行最大速度
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;		//角色松开移动键后减速快慢

	HeroCombatComponent = CreateDefaultSubobject<UHeroCombatComponent>(TEXT("HeroCombatComponent"));

	HeroUIComponent = CreateDefaultSubobject<UHeroUIComponent>(TEXT("HeroUIComponent"));

}

UPawnCombatComponent* AHeroCharacter::GetPawnCombatComponent() const
{
	return HeroCombatComponent;
}

UPawnUIComponent* AHeroCharacter::GetPawnUIComponent() const
{
	return HeroUIComponent;
}

UHeroUIComponent* AHeroCharacter::GetHeroUIComponent() const
{
	return HeroUIComponent;
}

//获取输入数据
void AHeroCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	//获取Vector的XY
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();
	//从玩家控制器控制的旋转中，只提取YAW（朝向旋转）
	const FRotator MovementRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);

	if (MovementVector.Y != 0.f)
	{	
		//将UE固定的本地前方向（FVector::ForwardVector），按照控制器的水平朝向（MovementRotation）旋转，得到世界空间的实际前进方向
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		//向角色施加移动输入指令（向前）
		AddMovementInput(ForwardDirection, MovementVector.Y);
	}

	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);

		AddMovementInput(RightDirection, MovementVector.X);
	}

}

void AHeroCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();

	if (LookAxisVector.X != 0.f)
	{
		AddControllerYawInput(LookAxisVector.X);
	}

	if (LookAxisVector.Y != 0.f)
	{
		AddControllerPitchInput(LookAxisVector.Y);
	}

}

//将输入标签传递给ASC
void AHeroCharacter::Input_AbilityInputPressed(FGameplayTag InInputTag)
{
	ARAbilitySystemComponent->OnAbilityInputPressed(InInputTag);
} 

void AHeroCharacter::Input_AbilityInputReleased(FGameplayTag InInputTag)
{
	ARAbilitySystemComponent->OnAbilityInputReleased(InInputTag);
}

//初始化GAS
void AHeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!CharacterStartUpData.IsNull())
	{
		if (UDataAsset_StartUpDataBase* LoadedData = CharacterStartUpData.LoadSynchronous())	//同步加载数据资产
		{
			LoadedData->GiveToAbilitySystemComponent(ARAbilitySystemComponent);		//将数据资产中的内容加载到ASC
		}
	}

}

//在这个函数中注册所有玩家输入的绑定规则
void AHeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();	//获取玩家
	//获取子系统（全局模块化管理工具）
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	check(Subsystem);
	//激活输入映射上下文（IMC），将配置好的输入映射规则（InputConfigDataAsset）添加到作用域中，优先级设为0
	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultMappingContext, 0);
	//检查并转换输入组件
	UAshesRebornInputComponent* AshesRebornInputComponent = CastChecked<UAshesRebornInputComponent>(PlayerInputComponent);	
	
	AshesRebornInputComponent->BindNativeInputAction(InputConfigDataAsset, AshesRebornGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
	AshesRebornInputComponent->BindNativeInputAction(InputConfigDataAsset, AshesRebornGameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);

	AshesRebornInputComponent->BindAbilityInputAction(InputConfigDataAsset, this, &ThisClass::Input_AbilityInputPressed, &ThisClass::Input_AbilityInputReleased);
}

void AHeroCharacter::BeginPlay()
{
	Super::BeginPlay();

}
