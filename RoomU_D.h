#pragma once
#include "DxLib.h"

class RoomU_D
{
private:
	float width;	// 横幅(x)
	float height;	// 高さ(y)
	float depth;	// 奥行き(z)

	// 4頂点の板(壁・床・天井など)を描画するヘルパー
	void DrawQuad(VECTOR p0, VECTOR p1, VECTOR p2, VECTOR p3,VECTOR  normal, unsigned int color)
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
	// 床の描画(ベース床＋ライン・パネル区切り)
	void DrawFloor()
	{

		float hw = GetHalfWidth();
		float hd = GetHalfDepth();
		float floorY = GetFloorY();

		unsigned int floorColor = GetColor(68, 72, 78);		//暗めのチャコールグレー床
		unsigned int panelLineColor = GetColor(45, 48, 54);	//パネル目的用の濃いグレー
		unsigned int accentLine = GetColor(120, 205, 240);	// 控えめな水色ライン

		// ベース床(手前:-hd ～ 奥:+hd)
		DrawQuad
		(
			VGet(-hw, floorY,  hd),
			VGet( hw, floorY,  hd),
			VGet(-hw, floorY, -hd),
			VGet( hw, floorY, -hd),
			VGet(0.0f, 1.0f, 0.0f),
			floorColor
		);

		/// 床のアクセントライン(左右の黄色いライン)
		DrawQuad
		(
			VGet(-hw * 0.55f, floorY + 0.5f,  hd * 0.9f),
			VGet(-hw * 0.48f, floorY + 0.5f,  hd * 0.9f),
			VGet(-hw * 0.55f, floorY + 0.5f, -hd * 0.9f),
			VGet(-hw * 0.48f, floorY + 0.5f, -hd * 0.9f),
			VGet(0.0f, 1.0f, 0.0f),
			accentLine
		);
		DrawQuad
		(
			VGet( hw * 0.48f, floorY + 0.5f,  hd * 0.9f),
			VGet( hw * 0.55f, floorY + 0.5f,  hd * 0.9f),
			VGet( hw * 0.48f, floorY + 0.5f, -hd * 0.9f),
			VGet( hw * 0.55f, floorY + 0.5f, -hd * 0.9f),
			VGet(0.0f, 1.0f, 0.0f),
			accentLine
		);

		// 奥行方向のパネル目的
		for (float z = -hd + 120.0f; z <= hd - 120.0f; z += 120.0f)
		{

			DrawCube3D
			(
				VGet(-hw + 10.0f, floorY, z - 2.0f),
				VGet( hw - 10.0f, floorY + 1.5f, z + 2.0f),
				panelLineColor,
				panelLineColor,
				TRUE
			);
		}
	}

	// 天井の描画(天井板＋リブ・スリット風ライト)
	void DrawCeiling()
	{
		float hw = GetHalfWidth();
		float hd = GetHalfDepth();
		float ceilY = GetFloorY() + height;

		unsigned int ceilColor = GetColor(202, 200, 198);	//やわらかい白系の天井
		unsigned int ribColor = GetColor(56, 60, 68);	// 引締め用のだーぐグレー梁
		unsigned int slitLightColor = GetColor(255, 224, 185); //暖色系スリット照明

		// 天井板
		DrawQuad
		(
			VGet(-hw, ceilY, -hd),
			VGet(hw, ceilY, -hd),
			VGet(-hw, ceilY, hd),
			VGet(hw, ceilY, hd),
			VGet(0.0f, -1.0f, 0.0f),
			ceilColor
		);

		// 天井の梁(リブ)とスリット状の照明ライン
		for (float z = -hd + 150.0f; z <= hd - 150.0f; z += 220.0f)
		{
			// 梁(リブ)
			DrawCube3D
			(
				VGet(-hw + 2.0f, ceilY - 24.0f, z - 12.0f),
				VGet( hw - 2.0f, ceilY,         z + 12.0f),
				ribColor,
				ribColor,
				TRUE
			);

			//梁のわきに細長い照明バーを設置(仮のスリットライト)
			DrawCube3D
			(
				VGet(-hw * 0.45f, ceilY - 20.0f, z + 22.0f),
				VGet( hw * 0.45f, ceilY - 16.0f, z + 30.0f),
				slitLightColor,
				slitLightColor,
				TRUE
			);
		}
	}
public:
	RoomU_D(float w = 800.0f, float h = 360.0f, float d = 1000.0f)
	{
		width = w;
		height = h;
		depth = d;
	}

	float GetFloorY() const { return -120.0f; }
	float GetHalfWidth() const { return width * 0.5f; }
	float GetHalfDepth() const { return depth * 0.5f; }

	void Draw()
	{
		SetUseLighting(TRUE);
		SetUseBackCulling(FALSE);

		DrawFloor();
		DrawCeiling();
	}
};