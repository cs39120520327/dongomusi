#include "PlayerStatusWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"

//ステータスの表示を更新する
void UPlayerStatusWidget::UpdateStatus(int32 Size, int32 Power, float ChargeTime, float MaxChargeTime)
{
	UpdateSize(Size);

	UpdatePower(Power);

	UpdateCharge(ChargeTime, MaxChargeTime);
}

//Sizeの表示を更新する
void UPlayerStatusWidget::UpdateSize(int32 Size)
{
	if (TXT_Size)
	{
		TXT_Size->SetText(FText::AsNumber(Size));
	}
}

//Powerの表示を更新する
void UPlayerStatusWidget::UpdatePower(int32 Power)
{
	if (TXT_Power)
	{
		TXT_Power->SetText(FText::AsNumber(Power));
	}
}

//Chargeの表示を更新する
void UPlayerStatusWidget::UpdateCharge(float ChargeTime, float MaxChargeTime)
{
	if (PB_Charge)
	{
		float Percent = 0.0f;

		if (MaxChargeTime > 0.0f)
		{
			Percent = FMath::Clamp(ChargeTime / MaxChargeTime, 0.0f, 1.0f);
		}

		PB_Charge->SetPercent(Percent);
	}
}