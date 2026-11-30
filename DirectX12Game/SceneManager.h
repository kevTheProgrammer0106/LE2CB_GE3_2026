#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "VirtualisEngine/Core/IScene.h"

/// <summary>
/// シーン管理。名前を付けて登録した複数のシーンから、「今表示するシーン」を切り替える。
/// SceneManager 自身も IScene なので、Application::AddScene でウィンドウに載せるだけで動く。
///
///   auto manager = std::make_unique<SceneManager>();
///   manager->AddScene("Title", std::make_unique<TitleScene>());
///   manager->AddScene("Game", std::move(gameScene));
///   manager->SetToggleKey(DIK_F3, "Title", "Game"); // F3 で タイトル <-> ゲーム
///   manager->RequestScene("Title");                 // 最初に表示するシーン
///
/// 設計上のポイント:
///   ・切り替えても旧シーンは破棄しない(登録した全シーンを生かしたまま、表示だけ切り替える)。
///     GameScene はエミッタごとにSRVスロットを使い、スロットは解放できないので、
///     切り替えのたびに作り直すとSRVヒープ(128個)がすぐ尽きてしまうため。
///   ・切り替えは「予約」して、次の Update の頭で反映する(描画の途中でシーンが変わらないように)
/// </summary>
class SceneManager : public IScene
{
public:
	SceneManager() = default;
	SceneManager(const SceneManager&) = delete;
	SceneManager& operator=(const SceneManager&) = delete;
	~SceneManager() override = default;

	/// シーンを名前付きで登録する(所有権はここに移る)。同じ名前なら置き換える
	void AddScene(const std::string& name, std::unique_ptr<IScene> scene);

	/// 次に表示するシーンを予約する。登録の無い名前は無視する
	void RequestScene(const std::string& name);

	/// 指定キーを押すたびに sceneA <-> sceneB を切り替える(ファンクションキーなど)
	void SetToggleKey(BYTE key, const std::string& sceneA, const std::string& sceneB);

	/// 今表示しているシーン名(まだ何も表示していなければ空)
	const std::string& GetCurrentSceneName() const
	{
		return currentName_;
	}

	// --- IScene: 今のシーンへそのまま渡す ---
	void DrawUi() override;
	void Update(float deltaTime, InputManager& input, float clientWidth, float clientHeight) override;
	void Draw(const RenderContext& context) override;
	/// 登録した全シーンの Shutdown を呼ぶ(二重に呼んでも安全)
	void Shutdown() override;

private:
	/// 予約があれば切り替える
	void ApplyPendingScene();

	std::unordered_map<std::string, std::unique_ptr<IScene>> scenes_; // 名前 -> シーン(全部生かしておく)
	IScene* current_ = nullptr;   // 今表示しているシーン(非所有)
	std::string currentName_;
	std::string pendingName_;     // 予約中のシーン名(空なら予約なし)

	// 切り替えキーの設定
	bool hasToggleKey_ = false;
	BYTE toggleKey_ = 0;
	std::string toggleA_;
	std::string toggleB_;

	bool shutdown_ = false;
};