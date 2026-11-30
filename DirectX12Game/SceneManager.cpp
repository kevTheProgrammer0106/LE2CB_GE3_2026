#include "SceneManager.h"

#include "VirtualisEngine/Platform/InputManager.h"

void SceneManager::AddScene(const std::string& name, std::unique_ptr<IScene> scene)
{
	// 表示中のシーンを置き換える場合は、古いポインタが残らないよう外しておく
	auto it = scenes_.find(name);
	if ( it != scenes_.end() && current_ == it->second.get() )
	{
		current_ = nullptr;
		currentName_.clear();
		pendingName_ = name; // 置き換えたシーンを、次の Update で改めて表示する
	}
	scenes_[name] = std::move(scene);
}

void SceneManager::RequestScene(const std::string& name)
{
	if ( scenes_.find(name) == scenes_.end() )
	{
		return; // 登録が無い名前は無視する
	}
	pendingName_ = name;
}

void SceneManager::SetToggleKey(BYTE key, const std::string& sceneA, const std::string& sceneB)
{
	hasToggleKey_ = true;
	toggleKey_ = key;
	toggleA_ = sceneA;
	toggleB_ = sceneB;
}

void SceneManager::ApplyPendingScene()
{
	if ( pendingName_.empty() )
	{
		return;
	}

	auto it = scenes_.find(pendingName_);
	if ( it != scenes_.end() && it->second )
	{
		// 旧シーンは破棄せず、表示するシーンだけを差し替える
		current_ = it->second.get();
		currentName_ = pendingName_;
	}
	pendingName_.clear();
}

void SceneManager::DrawUi()
{
	if ( current_ )
	{
		current_->DrawUi();
	}
}

void SceneManager::Update(float deltaTime, InputManager& input, float clientWidth, float clientHeight)
{
	// キーで切り替えを予約する(ImGuiが文字入力中のときは TriggerKey が false になる)
	if ( hasToggleKey_ && input.TriggerKey(toggleKey_) )
	{
		pendingName_ = ( currentName_ == toggleA_ ) ? toggleB_ : toggleA_;
	}

	// 予約があれば、更新の前に切り替える
	ApplyPendingScene();

	if ( current_ )
	{
		current_->Update(deltaTime, input, clientWidth, clientHeight);
	}
}

void SceneManager::Draw(const RenderContext& context)
{
	if ( current_ )
	{
		current_->Draw(context);
	}
}

void SceneManager::Shutdown()
{
	if ( shutdown_ )
	{
		return;
	}
	shutdown_ = true;

	// 表示していなかったシーンも GPU リソースを持っているので、全部終了させる
	for ( auto& pair : scenes_ )
	{
		if ( pair.second )
		{
			pair.second->Shutdown();
		}
	}
	current_ = nullptr;
	currentName_.clear();
	pendingName_.clear();
}