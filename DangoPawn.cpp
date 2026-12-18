//----------------------------------------------------------
//ファイル名：DangoPawn.cpp
//概　　　要：プレイヤーを制御するPawnオブジェクト
//制　作　者：25CU0108 小野寺玲
//作　成　日：2026/10/3
// 更新概要 ：10/3-プレイヤーの元となる球体のメッシュを適用、スプリングアームとカメラのコンポネントを設定
// 10/7-スプリングアームがプレイヤーを追尾するようにする（新しくBPを作ることで解決）
// マウスによる入力で視点操作ができるようにする
// 
//----------------------------------------------------------

#include "DangoPawn.h"
#include "Kismet/GameplayStatics.h"     //レベルを再読み込みするための UGameplayStatics が使えるようするため
#include "Components/SphereComponent.h"	//球体のコリジョンを利用するためのヘッダ
#include "EnhancedInputComponent.h"		//アクション（IA）とC++の関数を結びつけるためのヘッダ（BindAction）
#include "EnhancedInputSubSystems.h"	//入力ルール（IMC）をプレイヤーに適用・管理するためのヘッダ（AddMappingContext）
#include "DestructibleBase.h"			//破壊オブジェクトの関数を得るため
#include "PhysicalMaterials/PhysicalMaterial.h"	//摩擦力を動的に変更するためのヘッダ

//コンストラクタ
ADangoPawn::ADangoPawn()
	: m_pSphereCollision(NULL)
	, m_pCollectCollision(NULL)
	, m_pScene(NULL)
	, m_pSphereMesh(NULL)
	, m_pSpringArm(NULL)
	, m_pCamera(NULL)
	, m_pStatusWidget(NULL)
	, m_charaMoveInput(FVector2D::ZeroVector)
	, m_cameraRotateInput(FVector2D::ZeroVector)
	, m_CameraPtichLimit(FVector2D(-40.f, 20.f))
	, m_BaseArmLength(300.f)
	, m_TargetArmLength(300.f)
	, m_ArmLength(300.0f)
	, m_TargetScale(FVector::ZeroVector)
	, m_RotateTorque(50.f)
	, m_VelocityMax(8000.0f)
	, m_Velocity(0.0f)
	, m_Acceleration(1000.0f)
	, m_BaseAcceleration(m_Acceleration)
	, m_DangoAttack(1.f)
	, m_DangoScaleEXP(0.f)
	, m_DangoNextScaleEXP(2.f)
	, m_DangoBeforeScaleEXP(0.0f)
	, m_DangoScaleStep(1.f)
	, m_DangoScaleStepMax(20.f)
	, m_ArmSpeed(1.0f)
	, m_ScaleSpeed(0.7f)
	, m_ScaleMax(20.0f)
	, m_ScaleMin(1.0f)
	, m_PawnMass(150.0f)
	, m_bCanContorol(true)
	, m_bIsDrift(false)
	, m_DriftCount(0.f)
	, m_DriftCountMax(2.f)
	, m_pNormalMaterial(NULL)
	, m_pDriftMaterial(NULL)
	, m_pDefaultMappingContext(NULL)
	, m_pLookAction(NULL)
	, m_pMoveAction(NULL)
	, m_pScaleAction(NULL)
	, m_pPowerUPAction(NULL)
	, m_pDriftAction(NULL)
	, m_pResetAction(NULL)

{
	//毎フレームこのクラスのTick()を呼ぶかどうかを決めるフラグ
	PrimaryActorTick.bCanEverTick = true;

	//デフォルトプレイヤーとして設定
	/*
	「誰が自動的にこのPawnに憑依（Possess）して操作するか」を決定]
	キーボード、マウス、コントローラーなどの入力を、このPawnに自動的に流し込む役割を持つ
	*/
	AutoPossessPlayer = EAutoReceiveInput::Player0;

	//球体コリジョンの作成
	m_pSphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("m_pSphereCllision"));
	//コリジョンが生成されたら
	if (m_pSphereCollision != NULL)
	{

		//当たり判定を有効にする
		/*
		ECollisionEnabled:コンポーネントの衝突判定の「有効・無効のタイプ」を定義する列挙型
		QueryAndPhysics:衝突判定（Query）と物理演算（Physics）の両方を有効化する
		*/
		m_pSphereCollision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

		//衝突イベントが発生するようにする
		m_pSphereCollision->SetGenerateOverlapEvents(true);
		//衝突イベントを通知するようにする
		m_pSphereCollision->SetNotifyRigidBodyCollision(true);
		//RootComponentにコリジョンを設定
		/*
		RootComponent:キャラクターの土台となるコンポーネント。キャラクターのワールド内での位置、回転、大きさを決定する中心点となる。
		*/
		RootComponent = m_pSphereCollision;

	}

	//アイテム用コリジョンの作成
	m_pCollectCollision = CreateDefaultSubobject<USphereComponent>(TEXT("m_pCollectCollision"));

	//コリジョンが生成されたら
	if (m_pCollectCollision != NULL)
	{
		//コンポーネントを取り付ける
		m_pCollectCollision->SetupAttachment(RootComponent);
		//大きさの初期設定
		m_pCollectCollision->InitSphereRadius(m_ScaleMin + 30.0f);

	}

	//シーンクラスのオブジェクト作成
	m_pScene = CreateDefaultSubobject<USceneComponent>(TEXT("m_pScene"));
	if (m_pScene)
	{
		//メッシュを取り付ける
		m_pScene->SetupAttachment(RootComponent);
		//親の回転を引き継がないようにする
		m_pScene->SetAbsolute(false, true, false);
	}

	//球体メッシュのオブジェクトを生成
	/*
	CreateDefaultSubobject：コンポーネント（サブオブジェクト）を生成してこのクラスにくっつける関数
	C++のコンストラクタの中にのみ呼び出し可能
	TEXT("m_pSpringArm")：エディタ上での名前をm_pSpringArmとして管理する
	*/
	m_pSphereMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("m_pSphereMesh"));
	//メッシュが生成されたら
	if (m_pSphereMesh != NULL)
	{
		m_pSphereMesh->SetupAttachment(m_pScene);
	}


	//スプリングアームのオブジェクトを生成
	m_pSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("m_pSpringArm"));
	//スプリングアームが生成されたら
	if (m_pSpringArm != NULL)
	{
		//スプリングアームを取り付ける
		/*
		SetupAttachment:「このコンポーネントを、別のコンポーネントの子供としてくっつける」 ための関数（今回は親がRootComponent）
		*/
		m_pSpringArm->SetupAttachment(RootComponent);

		//アームの長さを設定
		m_pSpringArm->TargetArmLength = m_BaseArmLength;
		//マウスによる操作でアームが回転するように設定
		/*
		bUsePawnControlRotation:「マウスや右スティックの入力（視点移動）に合わせて、スプリングアーム（とカメラ）を回転させる」ための設定
		ControlRotation:キャラクターの体の向きとは別に、プレイヤーの入力を反映する視点用の回転データ
		*/
		m_pSpringArm->bUsePawnControlRotation = true;
		//カメラ追従ラグを設定
		m_pSpringArm->bEnableCameraLag = true;
		//カメラ追従ラグの速度の設定
		m_pSpringArm->CameraLagSpeed = 10.f;
		////カメラ回転ラグを設定
		//m_pSpringArm->bEnableCameraRotationLag = true;
		////カメラ回転ラグの速度設定
		//m_pSpringArm->CameraRotationLagSpeed = 10.f;

		//親の回転を引き継がないようにする（スプリングアームが一緒に回転しないようにする）
		m_pSpringArm->SetUsingAbsoluteRotation(true);
	}


	//カメラオブジェクトの設定
	m_pCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("m_pCamera"));
	//カメラとスプリングアームが生成されたら
	if (m_pCamera != NULL && m_pSpringArm != NULL)
	{
		//カメラをスプリングアームに取り付ける
		/*
		SocketName:スプリングアームの先端にある、カメラを固定するための専用の取り付け場所
		この指定がなければ、スプリングアームの根元にカメラが設定される。
		指定すると、スプリングアームが伸びきった先に取り付けられる。
		Socket:3Dモデルやコンポーネントの特定の位置に設定できる「接続ポイント（ソケット）」
		右手などにソケットを設定すると、右手に持つものをSetupAttachmentで設定すれば、右手に追従して持ったものも動く。
		*/
		m_pCamera->SetupAttachment(m_pSpringArm, USpringArmComponent::SocketName);
	}

}

//ゲームスタート時、または生成時に呼ばれる
void ADangoPawn::BeginPlay()
{
	//親クラスのBeginPlayを呼ぶ
	Super::BeginPlay();

	//全体のアクターの大きさを設定
	SetActorScale3D(FVector(m_ScaleMin));

	//IMCに登録
	//コントローラを取得し、プレイヤーでなければ終了
	/*
	APlayerContoroller:現実のプレイヤー（人間）の意思や操作入力をゲーム世界に伝えるためのクラス
	Controller:Pawnクラスが元から持っている変数。誰がこのポーンを操るかを記録している。
	プレイヤーが操っているなら、Castが成功。失敗するとnullptrを代入してくれる。

	入力による操作は、プレイヤーが操作しているものに覚えさせなければならないため、このチェックが必要。
	*/
	APlayerController* PlayerController = Cast<APlayerController>(Controller);
	if (PlayerController)
	{
		//ローカルプレイヤーの入力サブシステム（マネージャー）を取得し、無ければ即終了
		/*
		SubSystem：Unreal Engineが裏で勝手に起動してくれる「様々な機能のマネージャー」
		SubSystemの中から、EnhancedInputの管理者を呼べ。と指示している。
		GetLocalPlayer()で、このPCを操作しているコントローラを指定している。

		*/
		auto* SubSystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (SubSystem)
		{
			//条件をクリアしていればを登録
			/*
			第一引数：入力を適用するIMC（ルールブック）
			第二引数：入力の優先度。同じ入力による操作が同時に存在していても０に近い方が優先される。
			*/
			SubSystem->AddMappingContext(m_pDefaultMappingContext, 0);
		}
	}

	//コリジョンの設定
	if (m_pSphereCollision != NULL)
	{
		//質量を設定
		m_pSphereCollision->SetMassOverrideInKg(NAME_None, m_PawnMass, true);
		//慣性の強さを設定
		m_pSphereCollision->SetLinearDamping(1.0f);

		//当たり判定のプロファイル設定
		/*
		プロファイル設定：プロファイルで設定した名前を使って、同じプロフィール名の
		オブジェクトが持つコリジョンコンポーネントの衝突設定を一括で変更できる
		*/
		m_pSphereCollision->SetCollisionProfileName(TEXT("Player"));

		//物理演算を有効化
		m_pSphereCollision->SetSimulatePhysics(true);

		//衝突イベントが発生したときのコールバック関数を紐づけ
		m_pSphereCollision->OnComponentHit.AddDynamic(this, &ADangoPawn::OnHit);
	}

	//ウィジェットオブジェクトの設定
	m_pStatusWidget = CreateWidget<UPlayerStatusWidget>(GetWorld(), HUDWidgetClass);
	if (m_pStatusWidget)
	{

		//画面に表示する
		m_pStatusWidget->AddToViewport();

		//表示する値の初期化
		m_pStatusWidget->UpdateSize((int32)m_DangoScaleStep);
		m_pStatusWidget->UpdatePower((int32)m_DangoAttack);
		m_pStatusWidget->UpdateCharge(m_DriftCount, m_DriftCountMax);
	}

}

//毎フレームの更新処理
void ADangoPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//ドリフト処理
	UpdateDrift(DeltaTime);

	//移動の更新
	UpdateMove(DeltaTime);

	//アームの更新処理
	UpdateSpringArm(DeltaTime);

	//カメラの更新
	UpdateCamera(DeltaTime);

	//メッシュ回転の更新処理
	UpdateRotation(DeltaTime);

	//スケールの拡大縮小処理
	UpdateScale(DeltaTime);

	//プレイヤーの速度を更新
	m_Velocity = GetVelocity().Size();
}

//各入力関係メソッドとのバインド処理
void ADangoPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	//UEnhancedInputComponentにキャストしてバインド(キャストできなければ終了)
	/*
	UEnhancedInputComponent:プレイヤーからの入力をC++コードで処理・バインドするためのコンポーネントクラス
	PlayerInputComponent:プレイヤーによる入力とそれで実行したい関数の仲介をするコンポーネントクラス。
	主にバインダとしての役割がある。
	*/
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComponent)
	{
		//コールバック関数の登録
		/*
		BindAction 関数を使用してInput ActionとC++の関数を接続する
		BindAction関数内で指定しているm_pLookActionは、IAと接続する必要がある。（UEエディタで可能）
		第一引数：どのIAを対象とするか（接続はエディタ、宣言はC++で行う）
		第二引数：どんな状態のときに関数を実行するか（Triggeredは、入力が来ている間、毎フレーム実行する）
		第三引数：実行したい関数がどのオブジェクトに所属しているか
		第四引数：条件が満たされたときに、実際に呼び出すC++の関数（のアドレス）
		*/
		//視点操作の登録
		EnhancedInputComponent->BindAction(m_pLookAction, ETriggerEvent::Triggered, this, &ADangoPawn::Look);
		EnhancedInputComponent->BindAction(m_pLookAction, ETriggerEvent::Canceled, this, &ADangoPawn::LookCanceled);
		EnhancedInputComponent->BindAction(m_pLookAction, ETriggerEvent::Completed, this, &ADangoPawn::LookCanceled);
		//移動操作の登録
		EnhancedInputComponent->BindAction(m_pMoveAction, ETriggerEvent::Triggered, this, &ADangoPawn::Move);
		EnhancedInputComponent->BindAction(m_pMoveAction, ETriggerEvent::Canceled, this, &ADangoPawn::MoveCanceled);
		EnhancedInputComponent->BindAction(m_pMoveAction, ETriggerEvent::Completed, this, &ADangoPawn::MoveCanceled);
		//拡大縮小操作の登録
		EnhancedInputComponent->BindAction(m_pScaleAction, ETriggerEvent::Started, this, &ADangoPawn::Scale);
		//パワーアップ操作の登録
		EnhancedInputComponent->BindAction(m_pPowerUPAction, ETriggerEvent::Started, this, &ADangoPawn::PowerUp);
		//ドリフト操作の登録
		EnhancedInputComponent->BindAction(m_pDriftAction, ETriggerEvent::Started, this, &ADangoPawn::Drift);
		EnhancedInputComponent->BindAction(m_pDriftAction, ETriggerEvent::Triggered, this, &ADangoPawn::Drift);
		EnhancedInputComponent->BindAction(m_pDriftAction, ETriggerEvent::Completed, this, &ADangoPawn::Drift);
		//リセット操作の登録
		EnhancedInputComponent->BindAction(m_pResetAction, ETriggerEvent::Triggered, this, &ADangoPawn::Reset);

	}
}

//現在のプレイヤーの攻撃力を入手
float ADangoPawn::GetPlayerAttack() const
{
	return m_DangoAttack;
}

//プレイヤーの攻撃力をあげる
void ADangoPawn::AddPlayerAttack(float attack)
{
	m_DangoAttack += attack;

	//Powerの表示を更新する
	if (m_pStatusWidget)
	{
		m_pStatusWidget->UpdatePower(m_DangoAttack);
	}

	////入力の表示
	//GEngine->AddOnScreenDebugMessage(
	//	-1,
	//	5.0f,
	//	FColor::Green,
	//	FString::Printf(TEXT("PowerUP!!: %f"), m_DangoAttack)
	//);
}

//プレイヤーのスケールを上げる
void ADangoPawn::AddPlayerScale(float scale)
{
	if (scale != 0.0f)
	{
		//入力をスケール段階に反映
		m_DangoScaleStep += scale;
		//スケールの範囲を指定
		m_DangoScaleStep = FMath::Clamp(m_DangoScaleStep, 1, m_DangoScaleStepMax);

		//スケールから実際の大きさの倍率を計算し、目的地に設定

		//今現在のActorの大きさを得る
		FVector CurrentScale = GetActorScale3D();

		m_TargetScale = FVector(m_ScaleMin + (m_DangoScaleStep - 1.0) * m_ScaleSpeed);

		//スケールから実際の大きさの倍率を計算し、目的地に設定
		m_UseTargetScale = m_DangoScaleStep;
		//このフレームでの大きさを計算
		/*
		FVector(X,Y,Z)を、Floatのような一つの値で初期化すると、
		X,Y,Zそれぞれにその値が入ってくれる。
		*/

		//大きさを制限する
		m_TargetScale.X = FMath::Clamp(m_TargetScale.X, m_ScaleMin, m_ScaleMax);
		m_TargetScale.Y = FMath::Clamp(m_TargetScale.Y, m_ScaleMin, m_ScaleMax);
		m_TargetScale.Z = FMath::Clamp(m_TargetScale.Z, m_ScaleMin, m_ScaleMax);

		//質量は固定する
		if (m_pSphereCollision)
		{
			//質量を設定
			m_pSphereCollision->SetMassOverrideInKg(NAME_None, m_PawnMass * m_DangoScaleStep, true);
		}

		//スプリングアームの長さを大きさに応じて、スプリングアームの長さを指定
		if (m_pSpringArm)
		{
			m_TargetArmLength = m_BaseArmLength + m_BaseArmLength * (m_DangoScaleStep - 1) * 0.5f;
		}

		//Sizeの表示を更新する
		if (m_pStatusWidget)
		{
			m_pStatusWidget->UpdateSize(m_DangoScaleStep);
		}

	}
}

//プレイヤーのサイズ経験値を増やす
void ADangoPawn::AddScaleEXP(float scale)
{
	if (scale != 0.0f)
	{
		//経験値を反映（経験値がマイナスにならないようにする）
		m_DangoScaleEXP = FMath::Max(0.0f, m_DangoScaleEXP + scale);

	}
}

//与えるダメージを計算
float ADangoPawn::GetPlayerTotalPower()
{
	//スピードによって倍率アップ

	//倍率アップを受けられる最低速度
	float NormalVelocity = 600.0f;
	//倍率アップを最大で受けられる速度
	float MaxVelocity = 3000.0f;

	//0.0fから0.5fまでの値で倍率を計算
	//GetMappedRangeValueClamped:「ある範囲FVector2D（A～B）にある数値を、
	//別の範囲FVector2D（C～D）の割合に自動変換し、さらに範囲外にはみ出さないよう制限してくれる関数
	float SpeedBonusRatio = FMath::GetMappedRangeValueClamped(
		FVector2D(NormalVelocity, MaxVelocity),
		FVector2D(0.0f, 0.5f),
		m_Velocity
	);

	//(大きさレベル×２ + 攻撃力) × ドリフト時間による倍率アップ
	//小数点は切り捨て
	float TotalPower = floor((m_DangoScaleStep * 2.0f + m_DangoAttack) * (1.0f + SpeedBonusRatio));

	//入力の表示
	GEngine->AddOnScreenDebugMessage(
		-1,
		5.0f,
		FColor::Green,
		FString::Printf(TEXT("Power: %f"), TotalPower)
	);

	return TotalPower;
}

//プレイヤーが今向いている方向を得る
FVector ADangoPawn::GetPlayerTargetVector()
{
	FVector PlayerTargetVector(FVector::ZeroVector);

	if (m_pCamera)
	{
		//カメラの向いてる方向を得る
		PlayerTargetVector = m_pCamera->GetForwardVector();
		//Z成分をなくす
		PlayerTargetVector.Z = 0.0f;
	}

	return PlayerTargetVector;
}

//プレイヤーの速度を入手
float ADangoPawn::GetPlayerVelocity()
{
	return m_Velocity;
}

//現在のプレイヤーの大きさを入手
float ADangoPawn::GetPlayerScale() const
{
	return m_DangoScaleStep;
}

//カメラの更新処理
void ADangoPawn::UpdateCamera(float _deltaTime)
{
	//カメラがある確認
	if (!m_pCamera) { return; }
	
	//視点移動しているなら、入力をカメラに反映
	if (!m_cameraRotateInput.IsNearlyZero())
	{

		AddControllerPitchInput(m_cameraRotateInput.Y);
		AddControllerYawInput(m_cameraRotateInput.X);

	}

	//ドリフトが解除されていて、ドリフトのチャージ時間が0秒より大きいなら、
	if (!m_bIsDrift && m_DriftCount >= 0.f)
	{
		//チャージ時間の比率に応じてFOVを変更
		float FOV = 90.f + (3.f * (m_DriftCount / m_DriftCountMax));
		m_pCamera->FieldOfView = FOV;

		//FOVが90にある程度近づいたら90に固定
		if (m_pCamera->FieldOfView < 90.1f)
		{
			m_pCamera->FieldOfView = 90.f;
		}
	}

}

//スプリングアームの更新処理
void ADangoPawn::UpdateSpringArm(float _deltaTime)
{
	//スプリングアームが存在するか確認
	if (!m_pSpringArm) { return; }

	//目的の長さが設定されているか確認
	if (m_TargetArmLength != 0.0f || m_bIsDrift)
	{
		//アームの長さを更新
		m_ArmLength = m_TargetArmLength;

		//現在の長さを取得
		float CurrentLength = m_pSpringArm->TargetArmLength;

		//アームの長さが変わる速度(ドリフト中かどうかで変更)
		float ArmSpeed = (m_bIsDrift) ? 2.0f : 10.0f;

		//目標の長さ(ドリフト中は少し近づくようにする)
		float NewLength = FMath::FInterpTo(CurrentLength, m_TargetArmLength * (1 - 0.4f * m_bIsDrift), _deltaTime, ArmSpeed);


		//長さを適用
		m_pSpringArm->TargetArmLength = NewLength;

		//目標の長さになったら
		if (NewLength == m_TargetArmLength)
		{
			m_TargetArmLength = m_pSpringArm->TargetArmLength;
		}
	}
}

//移動処理
void ADangoPawn::UpdateMove(float _deltaTime)
{
	//入力があるか確認
	if (m_charaMoveInput.IsNearlyZero()) { return; }

	//プレイヤーが見ているカメラの角度を入手
	FRotator ControlRot = GetControlRotation();

	//カメラの角度から、移動のローカル軸を取得
	FRotator MoveRot = FRotator(0.0f, ControlRot.Yaw, 0.0f);

	////入力の表示
	//GEngine->AddOnScreenDebugMessage(
	//	-1,
	//	5.0f,
	//	FColor::Green,
	//	FString::Printf(TEXT("ControlRot: %s"), *MoveRot.ToString())
	//);

	//ローカル軸から、前と右のベクトルを取得
	/*
	FRotationMatrix(TorqueRot).GetUnitAxis(~~):角度（Rotator）を行列に変換し、そこから特定の方向の矢印（ベクトル）を抜き出す。
	EAxis::X：その角度から見た「正面」のベクトル
	EAxis::Y：その角度から見た「右」のベクトル
	*/
	FVector ForwardVector = FRotationMatrix(MoveRot).GetUnitAxis(EAxis::X);
	FVector RightVector = FRotationMatrix(MoveRot).GetUnitAxis(EAxis::Y);

	//方向ベクトルを作成
	FVector MoveDirection = (ForwardVector * m_charaMoveInput.Y) + (RightVector * m_charaMoveInput.X);
	//方向ベクトルを正規化
	MoveDirection.Normalize();

	//ドリフトによる加速度倍率
	float DriftMultiply = 1.f;
	
	//ドリフト解除状態で、チャージがされていたら、
	if (!m_bIsDrift && m_DriftCount > 0.f)
	{
		//カウント時間の比率で加速度倍率を変更
		DriftMultiply = 1.0f + 3.f * (m_DriftCount / m_DriftCountMax);

	}

	//////////////////////////

	//鈍足倍率
	float SlowMultiply = 1.0f;

	//鈍足エリア内なら
	if (m_SlowAreaCount > 0) {
		SlowMultiply = m_SlowMoveRate;

		UE_LOG(LogTemp, Warning, TEXT("SlowArea Hit"));

	}

	//速度を計算(チャージ時間の比率に応じて加速度を増加)
	FVector Velocity = MoveDirection * (m_Acceleration * DriftMultiply * SlowMultiply);

	////速度を計算(チャージ時間の比率に応じて加速度を増加)
	//FVector Velocity = MoveDirection * (m_Acceleration * DriftMultiply);

	///////////////////////////

	//加速度を反映
	m_pSphereCollision->AddForce(Velocity, NAME_None, true);

	//メッシュも移動方向に反映させる
	FRotator SceneRot = m_pScene->GetRelativeRotation();
	FRotator NewRot = MoveDirection.Rotation();

	//メッシュの追従を少し遅らせる
	SceneRot.Yaw = FMath::FixedTurn(
		SceneRot.Yaw,
		NewRot.Yaw,
		240.0f * _deltaTime
	);

	//回転を反映
	m_pScene->SetWorldRotation(SceneRot);


}

//回転処理
void ADangoPawn::UpdateRotation(float _deltaTime)
{
	if (!m_pSphereMesh) { return; }

	//現在の速度を得る
	float CurrentSpeed = m_pSphereCollision->GetPhysicsLinearVelocity().Size();
	//このフレームで進んだ距離を計算
	float DistanceMoved = CurrentSpeed * _deltaTime;

	//球体の半径を得る
	float SphereRadius = m_pSphereCollision->GetScaledSphereRadius();

	//このフレームの回転量を計算
	float RotationAngleRad = DistanceMoved / SphereRadius;
	//度数法に直す
	float RotationAngleDeg = FMath::RadiansToDegrees(RotationAngleRad);

	//回転を作る
	FRotator NewRot = FRotator(-RotationAngleDeg, 0.0f, 0.0f);

	//メッシュを回転させる
	m_pSphereMesh->AddLocalRotation(NewRot);
}

//スケール経験値でのスケール段階計算処理
void ADangoPawn::UpdateScaleEXP()
{
	//今回の経験値によるスケール段階の増減を記録
	float scaleDelta = 0.0f;

	//経験値が目標値に達していた時、スケール段階を変える。
	if (m_DangoScaleEXP >= m_DangoNextScaleEXP)
	{
		//スケールを足しこむ
		scaleDelta = 1.f;
	}
	//経験値が減って、前回の目標経験値を下回った時、サイズを小さくする
	else if (m_DangoScaleEXP < m_DangoBeforeScaleEXP)
	{
		//スケールを引く
		scaleDelta = -1.f;

	}

	//スケールの増減が起きている場合、スケールを反映
	if (scaleDelta != 0.f)
	{
		//スケールを変更
		m_DangoScaleStep += scaleDelta;

		//スケールの範囲を指定
		m_DangoScaleStep = FMath::Clamp(m_DangoScaleStep, 1.f, m_DangoScaleStepMax);

		//今現在のActorの大きさを得る
		FVector CurrentScale = GetActorScale3D();

		//スケールから実際の大きさの倍率を計算し、目的地に設定
		m_TargetScale = FVector(m_ScaleMin + (m_DangoScaleStep - 1.0) * m_ScaleSpeed);

		m_UseTargetScale = m_DangoScaleStep;

		//このフレームでの大きさを計算
		/*
		FVector(X,Y,Z)を、Floatのような一つの値で初期化すると、
		X,Y,Zそれぞれにその値が入ってくれる。
		*/

		//大きさを制限する
		m_TargetScale.X = FMath::Clamp(m_TargetScale.X, m_ScaleMin, m_ScaleMax);
		m_TargetScale.Y = FMath::Clamp(m_TargetScale.Y, m_ScaleMin, m_ScaleMax);
		m_TargetScale.Z = FMath::Clamp(m_TargetScale.Z, m_ScaleMin, m_ScaleMax);

		//質量は固定する
		if (m_pSphereCollision)
		{
			//質量を設定
			m_pSphereCollision->SetMassOverrideInKg(NAME_None, m_PawnMass, true);
		}

		//スプリングアームの長さを大きさに応じて、スプリングアームの長さを指定
		if (m_pSpringArm)
		{
			m_TargetArmLength = m_BaseArmLength + m_BaseArmLength * (m_DangoScaleStep - 1) * 0.5f;
		}

		//次のサイズの目標経験値を設定(必要経験値が２ずつ増えていく計算)
		m_DangoNextScaleEXP = m_DangoScaleStep * (m_DangoScaleStep + 1);
		//このサイズの目標経験値を記録(0以下にならないようにする)
		m_DangoBeforeScaleEXP = FMath::Max(m_DangoScaleStep * (m_DangoScaleStep - 1));

	}

	//Sizeの表示を更新する
	if (m_pStatusWidget)
	{
		m_pStatusWidget->UpdateSize(m_DangoScaleStep);
		m_pStatusWidget->UpdateEXP((int32)m_DangoScaleEXP, (int32)m_DangoBeforeScaleEXP, (int32)m_DangoNextScaleEXP);
	}

}



//スケールの拡大縮小処理
void ADangoPawn::UpdateScale(float _deltaTime)
{
	//現在の大きさを得る
	FVector CurrentScale = GetActorScale();

	//経験値でのスケール段階の増減を確かめる
	UpdateScaleEXP();

	//スケールの目的地が設定されていて、今のスケールと異なっているなら処理
	if (m_TargetScale != FVector::ZeroVector && CurrentScale.X != m_TargetScale.X)
	{
		//拡大縮小する速度
		float ScaleSpeed = 8.f;

		//スケールを徐々に変更していく
		FVector NewScale = FMath::VInterpTo(CurrentScale, m_TargetScale, _deltaTime, ScaleSpeed);

		//もしスケールが目的地に到達したら(差がすごく小さかったら)、目的地をZeroVectorにセット
		if (abs(m_TargetScale.X - CurrentScale.X) <= 0.1f)
		{
			m_TargetScale = FVector::ZeroVector;

			//そのタイミングで加速度も変更
			m_Acceleration = m_BaseAcceleration * (1.0 + (0.4f * (m_DangoScaleStep - 1.0f)));

			//入力の表示
			GEngine->AddOnScreenDebugMessage(
				-1,
				5.0f,
				FColor::Green,
				FString::Printf(TEXT("m_Acceleration: %f"), m_Acceleration)
			);

		}

		//スケールを反映
		SetActorScale3D(NewScale);
	}
}


//ドリフト処理
void ADangoPawn::UpdateDrift(float _deltaTime)
{
	//ドリフト状態か確認
	if (m_bIsDrift) 
	{ 
		//ドリフト時間を増加
		m_DriftCount += _deltaTime;

		//Chargeの表示を更新する
		if (m_pStatusWidget)
		{
			m_pStatusWidget->UpdateCharge(m_DriftCount, m_DriftCountMax);
		}

	}
	//ドリフト状態でない
	else
	{
		//チャージ時間が0より大きいなら
		if (m_DriftCount > 0.f)
		{
			//ドリフト時間を減らす
			m_DriftCount -= _deltaTime * 2.0f;

			//ある程度小さくなったら0に固定
			if (m_DriftCount < 0.01f)
			{
				m_DriftCount = 0.f;
			}

			//Chargeの表示を更新する
			if (m_pStatusWidget)
			{
				m_pStatusWidget->UpdateCharge(m_DriftCount, m_DriftCountMax);
			}

		}
	}

	

}

//慣性を設定
void ADangoPawn::SetLinearDamping(float _linearDamping)
{
	//コリジョンが存在するか確認
	if (!m_pSphereCollision) { return; }

	//渡された値で回転抵抗力を設定
	m_pSphereCollision->SetLinearDamping(_linearDamping);
}

//衝突したときのコールバック関数
void ADangoPawn::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	//破壊オブジェクトかどうか確認
	ADestructibleBase* DestObj = Cast<ADestructibleBase>(OtherActor);

	if (!DestObj)
	{
		return;
	}
	
	//ぶつかった相手のタグを確認
	if (!DestObj->ActorHasTag("canrebound"))
	{
		return;
	}

	//相手側のcanreboundタグを削除
	DestObj->Tags.Remove("canrebound");

	//速度を得る
	/*
	GetPhysicsLinearVelocity:指定した物理ボディ（Meshなど）が、ワールド空間内でどの方向へ
	どれだけの速さで動いているかを調べる。Velocity（向きと大きさを持つベクトル）を調べられる
	*/
	FVector Velocity = m_pSphereCollision->GetPhysicsLinearVelocity();

	//衝突面の法線を取得
	FVector Normal = Hit.Normal.GetSafeNormal() + FVector(0.0f, 0.0f, 0.3f);

	//衝突の強さを計算
	float ImpactStrength = FMath::Clamp(NormalImpulse.Size(), 20000.0f * m_DangoScaleStep, 40000.0f * m_DangoScaleStep);

	//入力の表示
	GEngine->AddOnScreenDebugMessage(
		-1,
		5.0f,
		FColor::Green,
		FString::Printf(TEXT("Length: %f"), ImpactStrength)
	);

	//速度に応じて、ぶつかった時の反動の強さを変える

	//壊せる大きさなら衝撃を加える
	float ScaleDifference = m_DangoScaleStep - DestObj->GetRequiredScale();

	//スケール差が0で壊せる状態、かつ、スケール差が2以下なら、跳ね返りを行う
	if (ScaleDifference >= 0 && 2 >= ScaleDifference)
	{
		m_pSphereCollision->AddImpulse(Normal * ImpactStrength, NAME_None, false);
	}
}

//アイテムコリジョンが衝突したときのコールバック関数
void ADangoPawn::OnItemOverlap(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	

}



//視点移動のコールバック関数
void ADangoPawn::Look(const FInputActionValue& Value)
{
	//FVector2Dとして値を取得
	/*
	FVector2D:Float型のVector2D
	FInputActionValue:「プレイヤーが何秒キーを押しているか」「どんな値が帰っているか」
	などの入力のデータをひとまとめにしているクラス
	Value.Get<型（bool,FVector2Dなど）>()で入力値を受け取れる。
	*/
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	////入力の表示
	//GEngine->AddOnScreenDebugMessage(
	//	-1,
	//	5.0f,
	//	FColor::Green,
	//	FString::Printf(TEXT("Vector: %s"), *LookAxisVector.ToString())
	//);

	//入力を視点に反映
	/*
	AddController○〇Input:プレイヤーコントローラーの回転量を加算するための関数
	*/
	//ｘ軸の入力はYawに反映
	//Y軸の入力はPitchに反映
	m_cameraRotateInput = FVector2D(LookAxisVector.X * 0.7f, LookAxisVector.Y * 0.7f);

}

//視点操作リセット用のコールバック関数
void ADangoPawn::LookCanceled()
{
	m_cameraRotateInput = FVector2D::ZeroVector;
}

//移動操作のコールバック関数
void ADangoPawn::Move(const FInputActionValue& Value)
{

	//FVector2Dとして値を取得し、入力に反映
	m_charaMoveInput = Value.Get<FVector2D>();

	//斜め移動の時は、ベクトルを正規化する
	if (m_charaMoveInput.X != 0.0f && m_charaMoveInput.Y != 0.0f)
	{
		m_charaMoveInput.Normalize();
	}
}

//移動操作リセット用のコールバック関数
void ADangoPawn::MoveCanceled()
{
	m_charaMoveInput = FVector2D::ZeroVector;

	////入力の表示
	//GEngine->AddOnScreenDebugMessage(
	//	-1,
	//	5.0f,
	//	FColor::Green,
	//	FString::Printf(TEXT("Vector: %s"), *m_charaMoveInput.ToString())
	//);
}

//拡大縮小操作のコールバック関数
void ADangoPawn::Scale(const FInputActionValue& Value)
{

	//入力をfloatで受け取る
	float ScalePower = Value.Get<float>();

	////入力の表示
	//GEngine->AddOnScreenDebugMessage(
	//	-1,
	//	5.0f,
	//	FColor::Green,
	//	FString::Printf(TEXT("Float: %s"), *Value.ToString())
	//);

	//スケールに反映する
	//AddPlayerScale(ScalePower);
	AddScaleEXP(ScalePower);
}

//移動操作のコールバック関数
void ADangoPawn::PowerUp(const FInputActionValue& Value)
{

	//入力をintで受け取る
	float addAttack = Value.Get<float>();

	//攻撃力をあげる
	AddPlayerAttack(addAttack);
}

//ドリフト操作のコールバック関数
void ADangoPawn::Drift(const FInputActionInstance& Instance)
{
	//イベントの状態を得る
	ETriggerEvent CurrentEvent = Instance.GetTriggerEvent();

	//イベントの状態で処理を分ける
	switch (CurrentEvent)
	{
		//押された瞬間
	case ETriggerEvent::Started:

		//ドリフト状態にする
		m_bIsDrift = true;

		////慣性を弱くする
		//SetLinearDamping(1.0f);
		//加速度を小さくする
		m_Acceleration /= 2.0f;

		m_pSphereCollision->SetPhysMaterialOverride(m_pDriftMaterial);

		//UE_LOG(LogTemp, Warning,
		//	TEXT("DRIFT ON: Torque=%f, Drift=%d"),
		//	m_RotateTorque,
		//	m_bIsDrift);


		break;

		//押されている間
	case ETriggerEvent::Triggered:

		break;

		//長押し後に離された時、もしくはすぐに離されたとき
	case ETriggerEvent::Completed:
	case ETriggerEvent::Canceled:

		//ドリフト状態になってるかどうか確認
		if (!m_bIsDrift) { return; }

		m_bIsDrift = false;
		////慣性を戻す
		//SetLinearDamping(1.0f);
		//加速度を元に戻す
		m_Acceleration = m_BaseAcceleration * (1.0 + (0.4f * (m_DangoScaleStep - 1.0f)));

		m_pSphereCollision->SetPhysMaterialOverride(m_pNormalMaterial);

		//0.7秒以上ドリフトした時のみ加速
		if (m_DriftCount >= 0.7f)
		{
			m_DriftCount = FMath::Clamp(m_DriftCount, 1.0f, m_DriftCountMax);

			//離されたら加速する

			//プレイヤーの正面方向のベクトル
			FVector ForwardVector = m_pScene->GetForwardVector();
			//Z方向は０にする
			ForwardVector.Z = 0.f;

			////入力の表示
			//GEngine->AddOnScreenDebugMessage(
			//	-1,
			//	5.0f,
			//	FColor::Green,
			//	FString::Printf(TEXT("DriftOFF:%s"), *ForwardVector.ToString())
			//);

			////衝撃を与えて加速
			m_pSphereCollision->AddImpulse(ForwardVector * 1000.0f * m_DriftCount * (1 + 0.1 * m_DangoScaleStep), NAME_None, true);

		}
		//規定秒以下なら、即リセット
		else
		{
			//ドリフト時間をリセット
			m_DriftCount = 0.f;
		}

		//アームの長さを戻す
		m_TargetArmLength = m_ArmLength;

		//Chargeの表示を更新する
		if (m_pStatusWidget)
		{
			m_pStatusWidget->UpdateCharge(m_DriftCount, m_DriftCountMax);
		}

		break;

	}
}

//Rキーを押した時に現在のレベルを再読み込みするリセット関数
void ADangoPawn::GameReset(const FInputActionValue& Value)
{
	// 現在のレベル名を取得
	FString LevelName = UGameplayStatics::GetCurrentLevelName(GetWorld(), true);

	// PIE用の接頭辞を除去
	LevelName.RemoveFromStart(GetWorld()->StreamingLevelsPrefix);

	// レベルを再読み込み
	UGameplayStatics::OpenLevel(this, FName(*LevelName));
}

//////////////
// 鈍足エリアに入ったとき
void ADangoPawn::AddSlowArea()
{
	m_SlowAreaCount++;
}

// 鈍足エリアから出たとき
void ADangoPawn::RemoveSlowArea()
{
	m_SlowAreaCount = FMath::Max(0, m_SlowAreaCount - 1);
}

