#pragma once
#include "../mem/mem.h"
#include "../sdk/offsets.hpp"
#include "../sdk/structs.hpp"
#include "../sdk/classes.hpp"
#include "../sdk/schemas.hpp"
#include <d3d.h>

#define CLIENT (uintptr_t)(GetModuleHandle("client.dll"))

class CUserCmd;
class CEntityList;
class CCSPlayerController;
class C_CSPlayerPawn;

namespace game {
	using namespace exitscam;
	static CUserCmd* pUserCmd = nullptr;
	static CEntityList* pEntityList = nullptr;
	inline PTR GetEntList() {
		return mem::read<PTR>(CLIENT + offsets::client_dll::dwEntityList);
	}
	inline uintptr_t* GetCSGOInput() {
		return mem::read<uintptr_t*>(CLIENT + offsets::client_dll::dwCSGOInput);
	}
	inline C_CSPlayerPawn* GetLPPawn() {
		return mem::read<C_CSPlayerPawn*>(CLIENT + offsets::client_dll::dwLocalPlayerPawn);
	}
	inline QAngle GetViewAngles() {
		return mem::read<QAngle>(CLIENT + offsets::client_dll::dwViewAngles);
	}
	inline void SetViewAngles(QAngle angle) {
		return mem::write(CLIENT + offsets::client_dll::dwViewAngles, angle);
	}
	inline D3DMATRIX GetViewMatrix() {
		return mem::read<D3DMATRIX>(CLIENT + offsets::client_dll::dwViewMatrix);
	}
	inline Vector3 WorldToScreen(const D3DMATRIX& vm, const Vector3& target, int mode = 0) {
		Vector3 to;
		float w = 0.0f;
		if (mode == 0) {
			to.x = vm._11 * target.x + vm._12 * target.y + vm._13 * target.z + vm._14;
			to.y = vm._21 * target.x + vm._22 * target.y + vm._23 * target.z + vm._24;
			w = vm._41 * target.x + vm._42 * target.y + vm._43 * target.z + vm._44;
		}
		else {
			to.x = vm._11 * target.x + vm._21 * target.y + vm._31 * target.z + vm._41;
			to.y = vm._12 * target.x + vm._22 * target.y + vm._32 * target.z + vm._42;
			w = vm._13 * target.x + vm._23 * target.y + vm._33 * target.z + vm._43;
		}
		if (w < 0.01f) return { 0,0,0 };
		to.x *= (1.0f / w);
		to.y *= (1.0f / w);
		float width = ImGui::GetIO().DisplaySize.x;
		float height = ImGui::GetIO().DisplaySize.y;
		float x = width / 2;
		float y = height / 2;
		x += 0.5f * to.x * width + 0.5f;
		y -= 0.5f * to.y * height + 0.5f;
		return { x, y, 0 };
	}
}