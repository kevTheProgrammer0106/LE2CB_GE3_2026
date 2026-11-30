#include "Game.h"

#include "GameAssets.h"
#include "GameScene.h"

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
	auto particleEditor = std::make_unique<ParticleEditor>();

	// Applicationに所有権を渡す前に、アクセス用ポインタを保持する
	gameScene_ = gameScene.get();
	particleEditor_ = particleEditor.get();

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

	// シーンの所有権をApplicationに移す
	application_.AddScene(
		application_.GetMainWindow(),
		std::move(gameScene)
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
	editorWindow_ = nullptr;

	initialized_ = false;
}