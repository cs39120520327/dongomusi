
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerStatusWidget.generated.h"

//前方宣言
class UTextBlock;
class UProgressBar;

UCLASS()
class ROLYPOLY2_API UPlayerStatusWidget : public UUserWidget
{
    GENERATED_BODY()

public:

   
    //SIZE表示
    UPROPERTY(meta = (BindWidget))
    UTextBlock* TXT_Size;

    //Size経験値バー表示
    UPROPERTY(meta = (BindWidget))
    UProgressBar* PB_SizeEXP;

    //POWER表示
    UPROPERTY(meta = (BindWidget))
    UTextBlock* TXT_Power;

    //CHARGEバー表示
    UPROPERTY(meta = (BindWidget))
    UProgressBar* PB_Charge;

    //ステータスの表示を更新する
    UFUNCTION(BlueprintCallable, Category = "UI")
    void UpdateStatus(int32 Size, int32 Power, float ChargeTime, float MaxChargeTime);

    //Sizeの表示を更新する
    UFUNCTION(BlueprintCallable, Category = "UI")
    void UpdateSize(int32 Size);

    //Sizeの経験値（下のバー）の表示を更新する
    UFUNCTION(BlueprintCallable, Category = "UI")
    void UpdateEXP(int32 EXP, int32 BeforeEXP, int32 NextEXP);

    //Powerの表示を更新する
    UFUNCTION(BlueprintCallable, Category = "UI")
    void UpdatePower(int32 Power);

    //Chargeの表示を更新する
    UFUNCTION(BlueprintCallable, Category = "UI")
    void UpdateCharge(float ChargeTime, float MaxChargeTime);

};