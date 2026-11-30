#pragma once

#include "VirtualisEngine/Core/Application.h"
#include "VirtualisEngine/Particle/ParticleLibrary.h"

class GameScene;
class ParticleEditor;

class Game
{
public:
	void Initialize(HINSTANCE instance);
	void Run();
	void Finalize();

private:
	// Applicationが所有するシーンより長く存続させる
	ParticleLibrary particleLibrary_;

	// ウィンドウ・シーン・DirectX関連の所有権を持つ
	Application application_;

	// Applicationが所有するオブジェクトへの非所有ポインタ
	AppWindow* editorWindow_ = nullptr;
	GameScene* gameScene_ = nullptr;
	ParticleEditor* particleEditor_ = nullptr;

	bool initialized_ = false;
};