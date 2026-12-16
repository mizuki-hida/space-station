#include "Room.h"

Room::Room(float w, float h, float d)
	: width(w)
	, height(h)
	, depth(d)
	, floorCeiling(w, h, d)
	, walls(w, h, d, floorCeiling.GetFloorY())
{
}

float Room::GetFloorY() const
{
	return floorCeiling.GetFloorY();
}

float Room::GetHalfWidth() const
{
	return width * 0.5f;
}

float Room::GetHalfDepth() const
{
	return depth * 0.5f;
}

void Room::Draw()
{
	SetUseLighting(TRUE);
	SetUseBackCulling(FALSE);

	// 部屋全体の光の届きやすさ
	SetGlobalAmbientLight(GetColorF(0.20f, 0.20f, 0.23f, 1.0f));

	// メインライトの向きと色
	ChangeLightTypePoint
	(
		VGet(0.0f, floorCeiling.GetFloorY() + height * 0.65f, 0.0f),	//ライトの位置
		1600.0f,	 //	有効距離
		0.0f,		 //	Atten0
		0.0008f,	 // Atten1
		0.0f		 // Atten2
	);
	SetLightDifColor(GetColorF(0.70f, 0.72f, 0.68f, 1.0f));
	SetLightSpcColor(GetColorF(0.15, 0.15f, 0.18f, 1.0f));

	bed.Draw(floorCeiling.GetFloorY());

	floorCeiling.Draw();
	walls.Draw();
}