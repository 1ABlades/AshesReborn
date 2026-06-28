// From 1ABlades.


#include "AbilitySystem/GEExecCalc/GEExecCalc_DamageTaken.h"
#include "AbilitySystem/ARAttributeSet.h"
#include "AshesRebornGameplayTag.h"

#include "AshesRebornDebugHelper.h"

struct FARDamageCapture
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower)
	DECLARE_ATTRIBUTE_CAPTUREDEF(DefensePower)
	DECLARE_ATTRIBUTE_CAPTUREDEF(DamageTaken)

	FARDamageCapture()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UARAttributeSet, AttackPower, Source, false)
		DEFINE_ATTRIBUTE_CAPTUREDEF(UARAttributeSet, DefensePower, Target, false)
		DEFINE_ATTRIBUTE_CAPTUREDEF(UARAttributeSet, DamageTaken, Target, false)
	}
};

static const FARDamageCapture& GetARDamageCapture()
{
	static FARDamageCapture ARDamageCapture;
	return ARDamageCapture;
}

UGEExecCalc_DamageTaken::UGEExecCalc_DamageTaken()
{
	/*Slow way of doing capture*/
	//FProperty* AttackPowerProperty = FindFieldChecked<FProperty>(	//根据字符串查找UObject的属性/函数/字段
	//	UARAttributeSet::StaticClass(),							//告诉函数使用该属性集
	//	GET_MEMBER_NAME_CHECKED(UARAttributeSet, AttackPower)	//安全获取字符串的宏
	//);
	//
	//FGameplayEffectAttributeCaptureDefinition AttackPowerCaptureDefinition(		//属性捕获规则
	//	AttackPowerProperty,								//捕获哪个属性（攻击力）
	//	EGameplayEffectAttributeCaptureSource::Source,		//捕获谁的（释放者）
	//	false												//是瞬间值还是实时值（实时）
	//);
	//
	//RelevantAttributesToCapture.Add(AttackPowerCaptureDefinition);	//向需要捕获的属性列表中添加捕获规则
	
	RelevantAttributesToCapture.Add(GetARDamageCapture().AttackPowerDef);
	RelevantAttributesToCapture.Add(GetARDamageCapture().DefensePowerDef);
	RelevantAttributesToCapture.Add(GetARDamageCapture().DamageTakenDef);
}

void UGEExecCalc_DamageTaken::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	const FGameplayEffectSpec& EffectSpec = ExecutionParams.GetOwningSpec();	//在GameplayEffectExecutionCalculation伤害执行计算类中获取当前正在运行的GEspec本体

	/*EffectSpec.GetContext().GetSourceObject();
	EffectSpec.GetContext().GetAbility();
	EffectSpec.GetContext().GetInstigator();
	EffectSpec.GetContext().GetEffectCauser();*/

	FAggregatorEvaluateParameters EvaluateParameters;		//Aggregator计算的条件设置，按哪些Tag/规则来计算属性值(攻击者和目标的标签状态，由下面两行传入)
	EvaluateParameters.SourceTags = EffectSpec.CapturedSourceTags.GetAggregatedTags();
	EvaluateParameters.TargetTags = EffectSpec.CapturedTargetTags.GetAggregatedTags();

	float SourceAttackPower = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetARDamageCapture().AttackPowerDef, EvaluateParameters, SourceAttackPower);		//读取攻击力-》SourceAttackPower
	/*Debug::Print(TEXT("SourceAttackPower"), SourceAttackPower);*/

	float BaseDamage = 0.f;
	int32 UsedLightAttackComboCount = 0;
	int32 UsedHeavyAttackComboCount = 0;

	for (const TPair<FGameplayTag, float>& TagMagnitude : EffectSpec.SetByCallerTagMagnitudes)
	{
		if (TagMagnitude.Key.MatchesTagExact(AshesRebornGameplayTags::Shared_SetByCaller_BaseDamage))
		{
			BaseDamage = TagMagnitude.Value;
			/*Debug::Print(TEXT("BaseDamage"), BaseDamage);*/
		}

		if (TagMagnitude.Key.MatchesTagExact(AshesRebornGameplayTags::Player_SetByCaller_AttackType_Light))
		{
			UsedLightAttackComboCount = TagMagnitude.Value;
			/*Debug::Print(TEXT("UsedLightAttackComboCount"), UsedLightAttackComboCount);*/
		}

		if (TagMagnitude.Key.MatchesTagExact(AshesRebornGameplayTags::Player_SetByCaller_AttackType_Heavy))
		{
			UsedHeavyAttackComboCount = TagMagnitude.Value;
			/*Debug::Print(TEXT("UsedHeavyAttackComboCount"), UsedHeavyAttackComboCount);*/
		}
	}

	float TargetDefensePower = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetARDamageCapture().DefensePowerDef, EvaluateParameters, TargetDefensePower);
	/*Debug::Print(TEXT("TargetDefensePower"), TargetDefensePower);*/

	if (UsedLightAttackComboCount != 0)
	{
		const float DamageIncteasePercentLight = (UsedLightAttackComboCount - 1) * 0.05f + 1.f;

		BaseDamage *= DamageIncteasePercentLight;
		/*Debug::Print(TEXT("BaseDamage"), BaseDamage);*/
	}

	if (UsedHeavyAttackComboCount != 0)
	{
		const float DamageIncteasePercentHeavy = UsedHeavyAttackComboCount * 0.15f + 1.f;

		BaseDamage *= DamageIncteasePercentHeavy;
		/*Debug::Print(TEXT("BaseDamage"), BaseDamage);*/
	}

	const float FinalDamageDone = BaseDamage * SourceAttackPower / TargetDefensePower;
	/*Debug::Print(TEXT("FinalDamageDone"), FinalDamageDone);*/

	if (FinalDamageDone > 0.f)
	{
		//将最终伤害写入DamageTaken属性
		OutExecutionOutput.AddOutputModifier(
			FGameplayModifierEvaluatedData(
				GetARDamageCapture().DamageTakenProperty,
				EGameplayModOp::Override,
				FinalDamageDone
			)
		);
	}
}
