#include "cheat.h"
#include "includes.h"
#include "imgui/imgui.h"
#include "sdk/classes.hpp"

namespace Render {
	static void Draw_Text(float_t x, float_t y, std::string text, ImU32 color, int fontSize) {
		ImGui::GetForegroundDrawList()->AddText(NULL, fontSize, ImVec2(x, y), color, text.c_str());
	}

	static void Draw_Text(ImVec2 pos, std::string text, ImU32 color, int fontSize) {
		Draw_Text(pos.x, pos.y, text, color, fontSize);
	}

	static void Draw_Text_Centered(float_t x, float_t y, float_t width, float_t height, std::string text, ImU32 color, int fontSize) {
		ImVec2 textSize = ImGui::CalcTextSize(text.c_str());
		ImGui::GetForegroundDrawList()->AddText(ImGui::GetFont(), fontSize, ImVec2(x + width / 2 - textSize.x / 2, y + height / 2 - textSize.y / 2), color, text.c_str());
	}

	static void Draw_Text_Centered(float_t x, float_t y, std::string text, ImU32 color, int fontSize) {
		ImVec2 textSize = ImGui::CalcTextSize(text.c_str());
		ImGui::GetForegroundDrawList()->AddText(ImGui::GetFont(), fontSize, ImVec2(x - textSize.x /2, y), color, text.c_str());
	}

	static void Draw_Text_Centered(ImVec2 pos, ImVec2 size, std::string text, ImU32 color, int fontSize) {
		Draw_Text_Centered(pos.x, pos.y, size.x, size.y, text, color, fontSize);
	}

	static void Draw_Text_Centered(ImVec2 pos, std::string text, ImU32 color, int fontSize) {
		Draw_Text_Centered(pos.x, pos.y, text, color, fontSize);
	}
}

namespace addies {
	PTR* entlist = nullptr;
}

bool m = true;
bool tp;
bool spin;

static CCSPlayerController* LocalPlayerController() {
	return game::GetLPPawn()->m_hController.GetAs<CCSPlayerController>();
}

enum ChickenType {
	Wild,
	Mine,
	Others
};

ImColor chickencolors[] = {
	ImColor(255, 255, 0),
	ImColor(0, 255, 0),
	ImColor(255, 0, 0)
};

static ImColor GetChickenEspColor(C_Chicken* chick, C_CSPlayerPawn* leader) {
	if (!leader)
		return chickencolors[ChickenType::Wild];
	if (leader == game::GetLPPawn())
		return chickencolors[ChickenType::Mine];
	return chickencolors[ChickenType::Others];
}

void cheat::menu()
{
	if (GetAsyncKeyState(VK_INSERT) & 1)
		m = !m;

	if (!m) return overlay();

	overlay();

	/*ImGui::Begin("megapaste");
	ImGui::End();*/
}

void cheat::overlay() {
	//something was here.. you can remove this wrapper
	_overlay();
}

void cheat::_overlay() {
	for (C_BaseEntity* _ : game::pEntityList->GetEntitiesByDesignerName("chicken")) {
		C_Chicken* chicken = reinterpret_cast<C_Chicken*>(_);
		Vector3 pos = game::WorldToScreen(game::GetViewMatrix(), chicken->m_pGameSceneNode->m_vecAbsOrigin);
		if (pos.IsEmpty())
			continue;
		char aBuf[43];
		auto leader = chicken->m_leader.Get();
		if (leader == nullptr) sprintf_s(aBuf, "CHICKEN");
		else sprintf_s(aBuf, "CHICKEN (%s)", leader->m_hController.GetAs<CCSPlayerController>()->m_sSanitizedPlayerName.Get());
		Render::Draw_Text_Centered(ImVec2(pos.x, pos.y + ImGui::GetFontSize()), aBuf, GetChickenEspColor(chicken, leader), 12);
	}
}

bool cheat::init() {

#ifdef _DEBUG
	AllocConsole();
	FILE* f;
	freopen_s(&f, "CONOUT$", "w", stdout);

	printf("Initializing...\n");
#endif
	addies::entlist = (PTR*)game::GetEntList();
#ifdef _DEBUG
	printf("EntityList: %p\n", addies::entlist);
#endif
	if (!mem::valid((PTR)addies::entlist))
	{
		assert(true && "PANIC: Entity list is complete bullshit");
		return false;
	}

	CEntityList* entityList = new CEntityList();
	entityList->Init(addies::entlist);

	game::pEntityList = entityList;

#ifdef _DEBUG

	printf("Initialized.\n");
#endif

	return true;
}

void cheat::deinit()
{
	return;
}