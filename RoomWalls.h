#pragma once
#include "DxLib.h"

// 4頂点の板(壁・床・天井など)を描画するヘルパー
	/*
	void DrawQuad(VECTOR p0, VECTOR p1, VECTOR p2, VECTOR p3,VECTOR normal, unsigned int color)
	{
		VERTEX3D vert[4];
		vert[0].pos = p0;
		vert[1].pos = p1;
		vert[2].pos = p2;
		vert[3].pos = p3;

		COLOR_U8 c = GetColorU8
		(
			(color >> 16) & 0xFF,
			(color >> 8) & 0xFF,
			color & 0xFF,
			255
		);

		for (int i = 0; i < 4; i++)
		{
			vert[i].dif = c;
			vert[i].spc = GetColorU8(40, 40, 50, 255);
			vert[i].norm = normal;
			vert[i].u = 0.0f;
			vert[i].v = 0.0f;
		}

		WORD index[6] = { 0, 1, 2, 2, 1, 3 };
		DrawPolygonIndexed3D(vert, 4, index, 2, DX_NONE_GRAPH, TRUE);
	}
	*/

// 戦闘前の部屋
class RoomWalls
{
private:
	float width;
	float height;
	float depth;
	float floorY;

	void DrawCapsuleWallRight(float hw, float floorY, float ceilY, float hd, unsigned int  trimColor)
	{
		float zMin = -105.0f;	// カプセルの開口幅
		float zMax = 105.0f;
		float recess = 120.0f;	// 壁から奥へへこむ深さ
		float xOuter = hw + recess;

		// 下段・上段の高さを設定(floorY = -120, ceilY = 240の想定)
		float lowBottom = floorY;		// -120
		float lowTop = floorY + 130.0f;	// 10
		float highBottom = lowTop + 16.0f;	// 26(間は厚み16の仕切り壁)
		float highTop = highBottom + 130.0f; // 156

		VECTOR nIn = VGet(-1.0f, 0.0f, 0.0f);

		// 開口より手前の壁(z: -hd　～　zMin)
		DrawCapsuleWallRight(VGet(hw, ceilY, zMin), VGet(hw, ceilY, -hd),
			VGet(hw, highTop, zMax, VGet(hw, floorY, -hd), nIn, wallColor);
	}
	
public:
	RoomWalls(float w = 800.0f, float h = 360.f, float d = 1000.f, float fY = -120.0f)
	{
		width = w;
		height = h;
		depth = d;
		floorY = fY;
	}

	float GetFloorY() const { return -120.0f; }
	float GetHalfWidth() const { return width * 0.5f; }
	float GetHalfDepth() const { return depth * 0.5f; }

	void Draw()
	{
		float hw = width * 0.5f;
		float hd = depth * 0.5f;
		float ceilY = floorY + height;

		unsigned int wallColor = GetColor(210, 208, 206);	// ソフトな白系壁[cite: 4]
		unsigned int ribColor = GetColor(56, 60, 68);		// 引締め用のダークグレー縦リブ[cite: 4]

		//左壁(-X)　→　内側向き(+X)
		DrawQuad
		(
			VGet(-hw, ceilY, -hd),
			VGet(-hw, ceilY, hd),
			VGet(-hw, floorY, -hd),
			VGet(-hw, floorY, hd),
			VGet(1.0f, 0.0f, 0.0f),
			wallColor
		);

		// 右壁(+X) →　内側向き(-X)
		DrawQuad
		(
			VGet( hw, ceilY, hd),
			VGet( hw, ceilY, -hd),
			VGet( hw, floorY, hd),
			VGet( hw, floorY, -hd),
			VGet(-1.0f, 0.0f, 0.0f),

			wallColor
		);

		// 奥壁(+Z)　→　内側向き(-Z)
		DrawQuad
		(
			VGet(-hw, ceilY, hd),
			VGet(hw, ceilY, hd),
			VGet(-hw, floorY, hd),
			VGet(hw, floorY, hd),
			VGet(0.0f, 0.0f, -1.0f),
			wallColor
		);

		// 手前壁(-z)　→　内側向き(+Z)
		DrawQuad
		(
			VGet(hw, ceilY, -hd),
			VGet(-hw, ceilY, -hd),
			VGet(hw, floorY, -hd),
			VGet(-hw, floorY, -hd),
			VGet(0.0f, 0.0f, 1.0f),
			wallColor
		);

		// 左右壁の縦リブ(天井リブの間隔に合わせて配置)
		for (float z = -hd + 150.0f; z <= hd - 150.0f; z += 220.0f)
		{
			DrawCube3D
			(
				VGet(-hw, floorY, z - 10.0f),
				VGet(-hw + 18.0f, ceilY, z + 10.0f),
				ribColor,
				ribColor,
				TRUE
			);

			DrawCube3D
			(
				VGet(hw - 18.0f, floorY, z - 10.0f),
				VGet(hw, ceilY, z + 10.0f),
				ribColor,
				ribColor,
				TRUE
			);
		}
	}
};