//---------------------------------------------------------
// ファイル名 : GameUtility.cpp
// 概要 : どこでも呼び出せる共通機能をまとめたユーティリティクラス
// 作成者 : 25CU0327 潘科銓
// 更新内容 : 2026/7/10 作成
//          : 202X/xx/xx ○○を追加、○○を修正
//---------------------------------------------------------

// インクルード
#include "GameUtility.h"
//#include "Testwidget.h"
#include "GameFramework/Actor.h"
#include "UObject/ConstructorHelpers.h"
#include "Containers/UnrealString.h"
#include "Engine/World.h"
#include "Engine.h"
#include "Kismet/GameplayStatics.h"


// タグからActorを取得
AActor* CGameUtility::GetActorFromTag(AActor* _pOwnerActor, const FName& _tag)
{
    if (_pOwnerActor == NULL) { return NULL; }

    // ゲーム全体に対するActorの検索処理はコストが高いため、BeginPlayで一回保存しておくだけにする
    // 検索対象は全てのActor
    TSubclassOf<AActor> findClass;
    findClass = AActor::StaticClass();
    TArray<AActor*> actors;
    UGameplayStatics::GetAllActorsOfClass(_pOwnerActor->GetWorld(), findClass, actors);

    if (actors.Num() > 0)
    {
        // そのActorの中を順番に検索
        for (int idx = 0; idx < actors.Num(); idx++)
        {
            AActor* pActor = Cast<AActor>(actors[idx]);

            // タグ名で判別する
            // (名前はエディタ上で重複した場合は内部の名前が変わるため、宛てにならない)
            if (pActor->ActorHasTag(_tag))
            {
                //// 確認用メッセージ出力
                //FString message = FString::Printf(TEXT("Founded Actor : ") + pActor->GetName());
                //UE_LOG(LogTemp, Warning, TEXT("%s"), *message);

                return pActor;

            }
        }
    }

    return NULL;
}

// 処理落ち補正値を取得
float CGameUtility::GetFpsCorrection(float _deltaTime)
{
    // 現在のFPSを測定
    float fps = 1.0f / _deltaTime;

    // 処理落ちしても、一定速度で処理するように補正
    // 60fps基準
    return (60.0f / fps);
}