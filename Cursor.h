#pragma once
#include "DxLib.h"

class ParallaxCamera
{
private:

	float targetX;			// カメラの注視点を管理する変数
	float targetY;
	float limitRange;		// マウスに合わせて動く最大の幅の変数
public:
	ParallaxCamera(float range = 150.0f)
	{
		targetX = 0.0f;
		targetY = 0.0f;
		limitRange = range;
	}

	//舞フレームのマウス座標をものにカメラを更新する関数
	void Update()
	{
		// マウス位置によるカメラ(注視点)の移動処理
		int mouseX, mouseY;
		GetMousePoint(&mouseX, &mouseY);


		// 画面中央を基準(0,0)としたときのずれを計算(-1.0f～1.0fの範囲に正規化)
		float centerX = 1280.0f / 2.0f;
		float centerY = 720.0f / 2.0f;
		float offsetX = (mouseX - centerX) / centerX;
		float offsetY = (mouseY = centerY) / centerY;



		float destX = offsetX * limitRange;
		float destY = -offsetY * limitRange;

		//滑らかに追従させるための補間(LERP)
		targetX += (destX - targetX) * 0.1f;
		targetY += (destY - targetY) * 0.1f;

		// カメラの位置は固定のまま、見つめる先をマウスの動きに合わせて変更
		SetCameraPositionAndTarget_UpVecY(
			VGet(0.0f, 0.0f, -500.0f),			//カメラの位置
			VGet(targetX, targetY, 0.0f)		//マウスに追従する視点
		);
	}
};