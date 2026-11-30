#pragma once

#include <functional>

#include "VirtualisEngine/Core/IScene.h"

/// <summary>
/// タイトル画面。背景は WindowRenderer のクリア色で、タイトル文字とボタンは ImGui で出す。
/// 「Start」ボタン(または切り替えキー)でゲームシーンへ移る。
/// </summary>
class TitleScene : public IScene
{
public:
	/// 「Start」ボタンが押されたときに呼ぶ処理(SceneManager::RequestScene などを入れる)
	void SetOnStart(std::function<void()> onStart)
	{
		onStart_ = std::move(onStart);
	}

	void DrawUi() override;
	void Update(float deltaTime, InputManager& input, float clientWidth, float clientHeight) override;
	void Draw(const RenderContext& context) override;

private:
	std::function<void()> onStart_;
	float time_ = 0.0f; // 「キーで切り替え」の文字を点滅させるための経過時間
};