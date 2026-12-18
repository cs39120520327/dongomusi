//----------------------------------------------------------
//ファイル名：DangoPawn.cpp
//概　　　要：プレイヤーを制御するPawnオブジェクト
//制　作　者：25CU0108 小野寺玲
//作　成　日：2026/10/3
//----------------------------------------------------------

//Ctrl + M -> Ctrl + H で複数行のコメントを非表示にしている

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "PlayerStatusWidget.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "DangoPawn.generated.h"

//前方宣言
class USphereComponent;
class UspringArmCoponent;
class UCameraComponent;
class UInputMappingContext;
class UUPhysicalMaterial;
class UInputAction;

UCLASS()
class ROLYPOLY2_API ADangoPawn : public APawn
{
	GENERATED_BODY()

public:
	//コンストラクタ
	ADangoPawn();

protected:
	//ゲームスタート時、または生成時に呼ばれる
	virtual void BeginPlay() override;

public:	
	//毎フレームの更新処理
	virtual void Tick(float DeltaTime) override;

	//各入力関係メソッドとのバインド処理
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//現在のプレイヤーの攻撃力を入手
	float GetPlayerAttack() const;

	//現在のプレイヤーの大きさを入手
	float GetPlayerScale()const;

	//プレイヤーの攻撃力をあげる
	void AddPlayerAttack(float attack);

	//プレイヤーのスケールを上げる
	void AddPlayerScale(float scale);

	//プレイヤーのサイズ経験値を増やす
	void AddScaleEXP(float scale);

	////////////////
	// 鈍足エリアに入ったとき
	void AddSlowArea();

	// 鈍足エリアから出たとき
	void RemoveSlowArea();
	////////////////
	
	//与えるダメージを計算
	float GetPlayerTotalPower();

	//プレイヤーが今向いている方向を得る
	FVector GetPlayerTargetVector();

	//プレイヤーの速度を得る
	UFUNCTION(BlueprintCallable)
	float GetPlayerVelocity();

private:
	//カメラの更新処理
	void UpdateCamera(float _deltaTime);
	//スプリングアームの更新処理
	void UpdateSpringArm(float _deltaTime);
	//移動処理
	void UpdateMove(float _deltaTime);
	//回転処理
	void UpdateRotation(float _deltaTime);
	//スケール経験値でのスケール段階計算処理
	void UpdateScaleEXP();
	//スケールの拡大縮小処理
	void UpdateScale(float _deltaTime);
	

	//ドリフト処理
	void UpdateDrift(float _deltaTime);

	//慣性を設定
	void SetLinearDamping(float _anglerDamping);

private:
	//変数
	//UPROPERTY
	//VisibleAnywhere:このコンポーネントをどこでも表示可能にする
	//EditAnywhere:このコンポーネントをどこでも表示、編集可能にする
	//BluePrintOnly:ブループリントで見ることはできるが値の編集はできない（変数保護）
	//Category:変数をその名前のグループでまとめて、整理する
	//AssetRegistrySearchable:変数をアセットレジストリに登録し、アセット上の検索などで値が見れるようにする
	//コンポーネント（動的変数）のポインタ管理について：コンポーネントは部品であるため、外付けで管理するものである。また、NULLチェックにより、正常に生成されてるかの確認、クラッシュ防止が可能。

	//球体コリジョン
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Collision, meta = (AllowPrivateAccess = "true"))
	USphereComponent* m_pSphereCollision;

	//アイテム用コリジョン
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Collision, meta = (AllowPrivateAccess = "true"))
	USphereComponent* m_pCollectCollision;

	//メッシュの方向のみを扱うシーンコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Mesh, meta = (AllowPrivateAccess = "true"))
	USceneComponent* m_pScene;

	//球体メッシュ
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Mesh, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* m_pSphereMesh;

	//スプリングアーム
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* m_pSpringArm;

	//カメラ
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* m_pCamera;

	//ウィジェットのBPのクラスを保持
	UPROPERTY(EditDefaultsOnly, Category = Widget)
	TSubclassOf<UUserWidget> HUDWidgetClass;

	//ステータスウィジェット
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Widget, meta = (AllowPrivateAccess = "true"))
	UPlayerStatusWidget* m_pStatusWidget;

	FVector2D m_charaMoveInput;		//キャラ移動入力量
	FVector2D m_cameraRotateInput;	//カメラ回転入力量

	float m_TargetArmLength;		//スプリングアームの距離を調整するための目的地
	float m_ArmLength;				//スプリングアームの距離
	FVector m_TargetScale;			//キャラのスケールの目的地		

	//カメラのピッチ制限
	UPROPERTY(EditAnywhere, Category = "Camera")
	FVector2D m_CameraPtichLimit;

	//基準となるスプリングアームの距離
	UPROPERTY(EditAnywhere, Category = "Camera")
	float m_BaseArmLength;

	//回転量
	UPROPERTY(EditAnywhere, Category = "Move")
	float m_RotateTorque;

	//最大速度
	UPROPERTY(EditAnywhere, Category = "Move")
	float m_VelocityMax;

	//最大速度
	UPROPERTY(EditAnywhere, Category = "Move")
	float m_Velocity;

	//加速度
	UPROPERTY(EditAnywhere, Category = "Move")
	float m_Acceleration;

	//加速度
	UPROPERTY(EditAnywhere, Category = "Move")
	float m_BaseAcceleration;

	//攻撃力
	UPROPERTY(EditAnywhere, Category = "Status")
	float m_DangoAttack;

	//サイズアップの経験値
	UPROPERTY(EditAnywhere, Category = "Status")
	float m_DangoScaleEXP;

	//次のサイズへの目標の経験値
	UPROPERTY(EditAnywhere, Category = "Status")
	float m_DangoNextScaleEXP;

	//前のサイズに戻る経験値
	UPROPERTY(EditAnywhere, Category = "Status")
	float m_DangoBeforeScaleEXP;

	//大きさの段階
	UPROPERTY(EditAnywhere, Category = "Status")
	float m_DangoScaleStep;

	//大きさの段階の上限
	UPROPERTY(EditAnywhere, Category = "Status")
	float m_DangoScaleStepMax;
	
	//アームの速さ
	UPROPERTY(EditAnywhere, Category = "Scaling")
	float m_ArmSpeed;

	//一回の拡大縮小の拡大量
	UPROPERTY(EditAnywhere, Category = "Scaling")
	float m_ScaleSpeed;

	//Pawn最大の大きさ
	UPROPERTY(EditAnywhere, Category = "Scaling")
	float m_ScaleMax;

	//Pawn最小の大きさ
	UPROPERTY(EditAnywhere, Category = "Scaling")
	float m_ScaleMin;

	//Pawnの重さ
	UPROPERTY(EditAnywhere, Category = "Scaling")
	float m_PawnMass;

	//操作可能な状態か
	bool m_bCanContorol;

	//ドリフト状態か
	bool m_bIsDrift;

	//何秒ドリフトしているか
	float m_DriftCount;

	//最大ドリフト時間
	float m_DriftCountMax;

protected:

	//衝突したときのコールバック関数
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	//アイテムコリジョンが衝突したときのコールバック関数
	UFUNCTION()
	void OnItemOverlap(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

protected:
	//物理マテリアルのポインタ

	//通常の物理マテリアル
	UPROPERTY(EditDefaultsOnly, Category = "Move")
	TObjectPtr<UPhysicalMaterial> m_pNormalMaterial;

	//ドリフト中の物理マテリアル
	UPROPERTY(EditDefaultsOnly, Category = "Move")
	TObjectPtr<UPhysicalMaterial> m_pDriftMaterial;


	//入力の管理をするIMCポインタ
	/*
	IMC(InputMappingContext):特定の状況（文脈）における、入力の割り当て（紐づけ）
	＝その場面用の操作ルールをまとめたルールブック、「この状況では、このボタンを押したら、このアクションを発動する」というルールを定義したもの。
	目的は、状況（コンテキスト）に合わせて、一瞬で操作ルールを切り替えるため
	*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* m_pDefaultMappingContext;

	//入力を記録する変数
	/*
	UInputAction(IA):ゲーム内でプレイヤーが起こすアクション（行動）を定義するクラス
	「どんな種類のデータを受け取るか」を決める役割(受け取るデータの型を決められる)
	「ボタン」と「プログラム」を切り離す役割（コントローラの違いをなくす）
	が主な役割。
	*/
	//マウスの入力を記録する変数ポインタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* m_pLookAction;
	
	//WASDの入力を記録する変数ポインタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* m_pMoveAction;

	//↑↓の入力を記録する変数ポインタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* m_pScaleAction;

	//Qの入力を記録する変数ポインタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* m_pPowerUPAction;

	//ドリフトの入力を記録する変数ポインタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* m_pDriftAction;

	//Rの入力を記録する変数ポインタ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* m_pResetAction;


	//視点操作のコールバック関数
	/*
	FInputValue：アクションが実行されたときの実際の値を表すための万能な箱（クラス）
	「プレイヤーが操作した瞬間」にだけ作られる一時的なデータ
	値がFloatでもBoolでもVector2Dでも、Value.Get<FVector2D>()といった書き方で取り出せる。
	*/
	void Look(const FInputActionValue& Value);

	//視点操作リセット用のコールバック関数
	void LookCanceled();

	//移動操作のコールバック関数
	void Move(const FInputActionValue& Value);

	//移動操作リセット用のコールバック関数
	void MoveCanceled();

	//拡大縮小操作のコールバック関数
	void Scale(const FInputActionValue& Value);

	//移動操作のコールバック関数
	void PowerUp(const FInputActionValue& Value);

	//ドリフト操作のコールバック関数
	void Drift(const FInputActionInstance& Instance);

	//Rキーを押した時に現在のレベルを再読み込みするリセット関数
	void GameReset(const FInputActionValue& Value);


	//大きさの参照
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dango")
	float m_UseTargetScale = 1.0f;
	
	//////////////////
private:
	//現在入っている鈍足エリアの数
	int32 m_SlowAreaCount = 0;

	//鈍足時の移動力倍率
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		Category = "Player|Move",
		meta = (AllowPrivateAccess = "true"))
	float m_SlowMoveRate = 0.5f;

};
