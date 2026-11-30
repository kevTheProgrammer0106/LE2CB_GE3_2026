#include "Game.h"

#include "GameAssets.h"
#include "GameScene.h"
#include "TitleScene.h"

#include <cassert>
#include <memory>

#include "VirtualisEngine/Platform/InputManager.h"
#include "VirtualisEngine/Tools/ParticleEditor.h"

void Game::Initialize(HINSTANCE instance)
{
	assert(!initialized_);

	// ============================================================
	// Applicationの初期化
	// ============================================================
	ApplicationDesc desc;

	desc.mainWindow.title = L"LE2C_29_メンドーザ_ケビン_ラルフ_パレルモ";
	desc.mainWindow.width = 1280;
	desc.mainWindow.height = 720;
	desc.targetFps = 60;

	application_.Initialize(instance, desc);

	// ============================================================
	// ゲームアセット
	// ============================================================
	GameAssets::Load(application_.GetAssets(), application_.GetDx());

	// ============================================================
	// Particle Editorウィンドウ
	// ============================================================
	WindowDesc editorDesc;

	editorDesc.title = L"Particle Editor";
	editorDesc.width = 960;
	editorDesc.height = 540;
	editorDesc.closeBehavior = WindowCloseBehavior::HideWindow;
	editorDesc.vsync = false;
	editorDesc.clearColor = { 0.0f, 0.0f, 0.0f, 1.0f };

	editorWindow_ = &application_.AddWindow(editorDesc);

	// ============================================================
	// シーンの生成と初期化
	// ============================================================
	auto gameScene = std::make_unique<GameScene>();
	auto titleScene = std::make_unique<TitleScene>();
	auto particleEditor = std::make_unique<ParticleEditor>();
	auto sceneManager = std::make_unique<SceneManager>();

	// Applicationに所有権を渡す前に、アクセス用ポインタを保持する
	gameScene_ = gameScene.get();
	particleEditor_ = particleEditor.get();
	sceneManager_ = sceneManager.get();

	// GameSceneを先に初期化してParticleLibraryにエミッタを登録する
	gameScene_->Initialize(
		application_.GetDx(),
		application_.GetAssets(),
		particleLibrary_
	);

	particleEditor_->Initialize(
		application_.GetDx(),
		particleLibrary_
	);

	// タイトルの「Start」ボタンでゲームシーンへ移る
	titleScene->SetOnStart([this] ()
	{
		if ( sceneManager_ )
		{
			sceneManager_->RequestScene(kGameSceneName);
		}
	});

	// SceneManagerに全シーンを登録する(切り替えても破棄されない)
	sceneManager->AddScene(kTitleSceneName, std::move(titleScene));
	sceneManager->AddScene(kGameSceneName, std::move(gameScene));

	// F3キーで タイトル <-> ゲーム を切り替える(F1:カメラ / F2:エディタ / F4:コライダー は使用済み)
	sceneManager->SetToggleKey(DIK_F3, kTitleSceneName, kGameSceneName);

	// 最初に表示するシーン
	sceneManager->RequestScene(kTitleSceneName);

	// メインウィンドウにはSceneManagerを載せる(所有権はApplicationへ)
	application_.AddScene(
		application_.GetMainWindow(),
		std::move(sceneManager)
	);

	application_.AddScene(
		*editorWindow_,
		std::move(particleEditor)
	);

	// ============================================================
	// フレーム処理
	// ============================================================

	// 外部のパーティクル設定ファイルを監視する
	application_.SetPreFrameCallback([this] (float deltaTime)
	{
		particleLibrary_.Update(deltaTime);
	});

	// ゲームからのエディタ操作要求を処理する
	application_.SetPostFrameCallback([this] (float)
	{
		// F2またはゲーム側の要求でエディタを表示する
		const bool openEditor =
			( gameScene_ && gameScene_->ConsumeOpenEditorRequest() ) ||
			application_.GetMainWindow().GetInput().TriggerKey(DIK_F2);

		if ( openEditor && editorWindow_ )
		{
			Application::BringToFront(*editorWindow_);
		}

		// 特定のエミッタをエディタで選択する
		int editIndex = -1;

		if ( particleLibrary_.ConsumeEditRequest(editIndex) )
		{
			if ( particleEditor_ )
			{
				particleEditor_->SelectEntry(editIndex);
			}

			if ( editorWindow_ )
			{
				Application::BringToFront(*editorWindow_);
			}
		}
	});

	initialized_ = true;
}

void Game::Run()
{
	assert(initialized_ && "Call Initialize() before Run().");

	application_.Run();
}

void Game::Finalize()
{
	// Run()終了時に呼ばれていなければ、ここでシーンを終了する
	application_.Finalize();

	// Applicationがシーンを破棄したため、非所有ポインタをクリアする
	gameScene_ = nullptr;
	particleEditor_ = nullptr;
	sceneManager_ = nullptr;
	editorWindow_ = nullptr;

	initialized_ = false;
}