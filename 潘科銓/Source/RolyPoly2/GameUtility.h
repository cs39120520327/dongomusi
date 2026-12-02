//---------------------------------------------------------
// ファイル名 : GameUtility.h
// 概要 : どこでも呼び出せる共通機能をまとめたユーティリティクラス
// 作成者 : 25CU0327 潘科銓
// 更新内容 : 2026/7/10 作成
//          : 202X/xx/xx ○○を追加、○○を修正
//---------------------------------------------------------

// インクルードガード
#pragma once


// 前方宣言
class FString;
class UTestwidget;
class AActor;

class CGameUtility
{
    // ユーティリティクラスのため、メンバ関数はpublicに
public:
    // タグからActorを取得
    static AActor* GetActorFromTag(AActor* _pOwnerActor, const FName& _tag);

    // 処理落ち補正値を取得
    static float GetFpsCorrection(float _deltaTime);
};