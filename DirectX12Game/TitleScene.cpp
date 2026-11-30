#include "TitleScene.h"

#include <cmath>

#ifdef USE_IMGUI
#include "externals/imgui/imgui.h"
#endif

void TitleScene::DrawUi()
{
#ifdef USE_IMGUI
	// 画面中央に、枠なしの小さなウィンドウを置く
	const ImGuiViewport* viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(
		ImVec2(viewport->Pos.x + viewport->Size.x * 0.5f, viewport->Pos.y + viewport->Size.y * 0.5f),
		ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::SetNextWindowBgAlpha(0.0f);

	const ImGuiWindowFlags flags =
		ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings;

	if ( ImGui::Begin("TitleScreen", nullptr, flags) )
	{
		// タイトル文字(フォントは既定のASCIIのみなので英字で表示する)
		ImGui::SetWindowFontScale(3.0f);
		ImGui::Text("VirtualisEngine Demo");
		ImGui::SetWindowFontScale(1.0f);

		ImGui::Spacing();
		if ( ImGui::Button("Start", ImVec2(160.0f, 40.0f)) )
		{
			if ( onStart_ )
			{
				onStart_();
			}
		}

		// ゆっくり点滅する案内文
		const float alpha = 0.5f + 0.5f * std::sin(time_ * 3.0f);
		ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, alpha), "Press F3 to switch Title / Game");
	}
	ImGui::End();
#endif
}

void TitleScene::Update(float deltaTime, InputManager& input, float clientWidth, float clientHeight)
{
	( void ) input;
	( void ) clientWidth;
	( void ) clientHeight;
	time_ += deltaTime;
}

void TitleScene::Draw(const RenderContext& context)
{
	// 3Dの描画物は無い(背景はクリア色)。タイトル文字はImGuiが最後に重ねる
	( void ) context;
}