#pragma once
/*
* 使用素材URL↓
* スカイボックス
*https://tools.wwwtyro.net/space-3d/index.html#animationSpeed=1.4759784507146199&fov=50&nebulae=false&pointStars=true&resolution=4096&seed=7flqrowc5gg0&stars=true&sun=false
*
*/
#include "DxLib.h";

//スカイボックス
class SkyBox
{

private:
	int tex[6];	// 6舞の画像ハンドルを隠蔽(カプセル化)
	float size;	//スカイボックスの大きさ

public:

	//コンストラクタ(初期化)
	SkyBox(float boxSize = 500.0f)
	{
		size = boxSize;

		// 念のために、最初にすべて[-1(未ドロー状態)]で初期化しておく
		for (int i = 0; i < 6; i++)
		{
			tex[i] = -1;
		}

		tex[0] = LoadGraph("skybox/front.png");
		tex[1] = LoadGraph("skybox/back.png");
		tex[2] = LoadGraph("skybox/left.png");
		tex[3] = LoadGraph("skybox/right.png");
		tex[4] = LoadGraph("skybox/top.png");
		tex[5] = LoadGraph("skybox/bottom.png");
	}

		//各面の頂点データと描画を一気に実行するヘルパーラムダ、あるいは個別描画
	void DrawPlane(int texHandle,
		VECTOR p0, VECTOR p1, VECTOR p2, VECTOR p3)
	{
		VERTEX3D vert[4];

		// 4つの頂点の座標を設定
		vert[0].pos = p0;
		vert[1].pos = p1;
		vert[2].pos = p2;
		vert[3].pos = p3;

		//すべての頂点の色を白にする
		for (int i = 0; i < 4; i++)
		{
			vert[i].dif = GetColorU8(255, 255, 255, 255);
			vert[i].spc = GetColorU8(0, 0, 0, 0);
			vert[i].norm = VGet(0.0f, 0.0f, 0.0f);
		}

		// テクスチャのUV座標(画像のどの部分を使うか)
		vert[0].u = 0.0f; vert[0].v = 0.0f;
		vert[1].u = 1.0f; vert[1].v = 0.0f;
		vert[2].u = 0.0f; vert[2].v = 1.0f;
		vert[3].u = 1.0f; vert[3].v = 1.0f;

		//ポリゴンを描画(三角形2枚で四角形を作る：インデックス指定)
		// 内側を向くように描画するため、頂点の順序に注意します
		WORD index[6] = { 0, 1, 2,  2, 1, 3 };

		DrawPolygonIndexed3D(vert, 4, index, 2, texHandle, TRUE);
	}

	//描画
	void Draw()
	{
		// 現在のカメラの座標を取得
		VECTOR camPos = GetCameraPosition();

		// 背景を一番奥に描画するための設定
		//ほかの3Dオブジェクトに隠されないように,深度バッファの書き込みをオフにする

		SetWriteZBufferFlag(FALSE);
		SetUseZBuffer3D(FALSE);
		SetUseBackCulling(FALSE);	//裏面も表示できるようにカリングオフにする
		SetUseLighting(FALSE);		//ライディングを無効にする

		//半分のサイズ(中心からそれぞれの壁までの距離)
		float s = size / 2.0f;

		/*-- カメラを中心とした各面の座標を計算 --*/

		//前
		VECTOR f0 = VAdd(camPos, VGet(-s,  s,  s));
		VECTOR f1 = VAdd(camPos, VGet( s,  s,  s));
		VECTOR f2 = VAdd(camPos, VGet(-s, -s,  s));
		VECTOR f3 = VAdd(camPos, VGet( s, -s,  s));
		DrawPlane(tex[0], f0, f1, f2, f3);

		//後ろ
		VECTOR b0 = VAdd(camPos, VGet( s,  s, -s));
		VECTOR b1 = VAdd(camPos, VGet(-s,  s, -s));
		VECTOR b2 = VAdd(camPos, VGet( s, -s, -s));
		VECTOR b3 = VAdd(camPos, VGet(-s, -s, -s));
		DrawPlane(tex[1], b0, b1, b2, b3);

		//左
		VECTOR l0 = VAdd(camPos, VGet(-s,  s, -s));
		VECTOR l1 = VAdd(camPos, VGet(-s,  s,  s));
		VECTOR l2 = VAdd(camPos, VGet(-s, -s, -s));
		VECTOR l3 = VAdd(camPos, VGet(-s, -s,  s));
		DrawPlane(tex[2], l0, l1, l2, l3);

		//右
		VECTOR r0 = VAdd(camPos, VGet( s,  s,  s));
		VECTOR r1 = VAdd(camPos, VGet( s,  s, -s));
		VECTOR r2 = VAdd(camPos, VGet( s, -s,  s));
		VECTOR r3 = VAdd(camPos, VGet( s, -s, -s));
		DrawPlane(tex[3], r0, r1, r2, r3);

		//上
		VECTOR t0 = VAdd(camPos, VGet(-s,  s, -s));
		VECTOR t1 = VAdd(camPos, VGet( s,  s, -s));
		VECTOR t2 = VAdd(camPos, VGet(-s,  s,  s));
		VECTOR t3 = VAdd(camPos, VGet( s,  s,  s));
		DrawPlane(tex[4], t0, t1, t2, t3);

		//下
		VECTOR d0 = VAdd(camPos, VGet(-s, -s,  s));
		VECTOR d1 = VAdd(camPos, VGet( s, -s,  s));
		VECTOR d2 = VAdd(camPos, VGet(-s, -s, -s));
		VECTOR d3 = VAdd(camPos, VGet( s, -s, -s));
		DrawPlane(tex[5], d0, d1, d2, d3);
		
		//元の設定に戻す
		SetUseLighting(TRUE);
		SetUseBackCulling(TRUE);
		SetWriteZBufferFlag(TRUE);
		SetUseZBuffer3D(TRUE);
	}

	//　デストラクタ(画像の解放)
	~SkyBox()
	{
		for (int i = 0; i < 6; i++)
		{
			// -1ではない（=ちゃんとロードされている）」場合だけ削除する
			if (tex[i] != -1)
			{
				DeleteGraph(tex[i]);
				tex[i] = -1;	//二重開放を防ぐために-1に戻す
			}
		}
	}
};

