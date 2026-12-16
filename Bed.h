#pragma once
#include "DxLib.h"

class Bed
{
private:
	VECTOR pos;		// ベッドの中心座標
	float width;	// 横幅
	float length;	//長さ

public:
	Bed(VECTOR centerPos, float w = 110.0f, float l = 210.0f)
		: pos(centerPos)
		, width(w)
		, length(l)
	{
	}

	void Draw(float floorY)
	{
		float halfW = width * 0.5f;
		float halfL = length * 0.5f;

		float baseHeight = 18.0f; // 土台フレームの高さ
		float mattressHeight = 14.0f; // マットレスの厚み

		unsigned int frameColor		= GetColor(52, 56, 62);		//	ダークグレーのフレーム
		unsigned int mattressColor	= GetColor(235, 118, 42);	//	映えるオレンジのマットレス
		unsigned int pillowColor = GetColor(225, 222, 218);		//	少し落ち着いた白系の枕

		float y0 = floorY;
		float y1 = y0 + baseHeight;
		float y2 = y1 + mattressHeight;

		DrawCube3D
		(
			VGet(pos.x - halfW, y0, pos.z - halfL),
			VGet(pos.x + halfW, y1, pos.z + halfL),
			frameColor,
			frameColor,
			TRUE
		);

		// オレンジ色のマットレス
		DrawCube3D
		(
			VGet(pos.x - halfW * 0.92f, y1, pos.z - halfL * 0.94f),
			VGet(pos.x + halfW * 0.92f, y2, pos.z + halfL * 0.94f),
			mattressColor,
			mattressColor,
			TRUE
		);

		// 奥側の枕
		float pillowZCenter = pos.z + halfL * 0.65;
		float pillowHalfW	= width * 0.34f;
		float pillowHalfL	= length * 0.12f;

		DrawCube3D
		(
			VGet(pos.x - pillowHalfW, y2, pillowZCenter - pillowHalfL),
			VGet(pos.x + pillowHalfW, y2 + 6.0f, pillowZCenter + pillowHalfL),
			pillowColor,
			pillowColor,
			TRUE
		);
	}
};