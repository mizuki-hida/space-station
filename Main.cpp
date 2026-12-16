/*
* 使用素材URL↓
* 
* 
* 
* 
*/

/*
前回の進捗　壁に光が当たってなくて暗く見えるのを治す
*/
#include "DxLib.h"
#include "SkyBox.h"
#include "Cursor.h"
#include "Title.h"
#include "Room.h"
#include <cmath>

enum Scene
{
	SCENE_TITLE,
	SCENE_ROOM,
	SCENE_GAME,
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	ChangeWindowMode(TRUE);
	SetGraphMode(1280, 720, 32);

	if (DxLib_Init() == -1) return -1;
	SetDrawScreen(DX_SCREEN_BACK);

	// カメラの初期値設定
	SetupCamera_Perspective(65.0f * DX_PI_F / 180.0f);
	SetCameraNearFar(10.0f, 20000.0f);		// 遠くまで描画ができるようにする
	SetCameraPositionAndTarget_UpVecY(VGet(0.0f, 0.0f, -500.0f), VGet(0.0f, 0.0f, 0.0f));

	// この瞬間にコンストラクタが動いて画像が読み込まれる
	SkyBox skybox(10000.0f);
	TitleScene title;				// タイトル画面のインスタンス作成
	ParallaxCamera camera(150.0f);	//	インスタンス化
	Room room(800.0f, 360.0f, 1000.0f);
	Scene currentScene = SCENE_TITLE; // 現在のシーンを[タイトル]に初期化

	//部屋シーン用のプレイヤー(カメラ)状態
	VECTOR playerPos = VGet(0.0f, room.GetFloorY() + 110.0f, -300.0f);
	float yaw = 0.0f;	//左右の向き
	float pitch = 0.0;	//上下の向き

	// メインループ
	while (ProcessMessage() == 0 && ClearDrawScreen() == 0)
	{
		
		if (currentScene == SCENE_TITLE)
		{

			// カメラの更新
			camera.Update();

			//描画処理
			skybox.Draw();
			//　その手前にタイトルUIを描画し、ボタンの結果を受け取る
			int action = title.UpdateAndDraw();
			if (action == 1)
			{
				// [GAME START] が押されたときの処理
				playerPos = VGet(0.0f, room.GetFloorY() + 110.0f, -300.0f);
				yaw = 0.0f;
				pitch = 0.0f;
				currentScene = SCENE_ROOM;
			}
			else if (action == 2)
			{
				// [EXIT]が押されたらループを抜け終了
				break;
			}
		}
		else if (currentScene == SCENE_ROOM)
		{
		

			// 視点の回転(左右・上下矢印キー)
			const float rotSpeed = 0.03f;
			if (CheckHitKey(KEY_INPUT_LEFT))   yaw -= rotSpeed;
			if (CheckHitKey(KEY_INPUT_RIGHT))  yaw += rotSpeed;
			if (CheckHitKey(KEY_INPUT_UP))     pitch += rotSpeed * 0.7f;
			if (CheckHitKey(KEY_INPUT_DOWN))   pitch -= rotSpeed * 0.7f;

			//上下を向きすぎないよう制限
			const float maxPitch = 1.1f;
			if (pitch >  maxPitch) pitch =  maxPitch;
			if (pitch < -maxPitch) pitch = -maxPitch;

			// 現在の向きの前方ベクトルと右ベクトルを計算
			VECTOR forward = VGet(sinf(yaw), 0.0f,  cosf(yaw));
			VECTOR right   = VGet(cosf(yaw), 0.0f, -sinf(yaw));

			// WASDで移動
			const float moveSpeed = 5.0f;
			if (CheckHitKey(KEY_INPUT_W)) { playerPos.x += forward.x * moveSpeed; playerPos.z += forward.z * moveSpeed; }
			if (CheckHitKey(KEY_INPUT_S)) { playerPos.x -= forward.x * moveSpeed; playerPos.z -= forward.z * moveSpeed; }
			if (CheckHitKey(KEY_INPUT_D)) { playerPos.x += right.x   * moveSpeed; playerPos.z += right.z   * moveSpeed; }
			if (CheckHitKey(KEY_INPUT_A)) { playerPos.x -= right.x   * moveSpeed; playerPos.z -= right.z   * moveSpeed; }

			// 壁の外へ出ないように制限
			float margin = 40.0f;
			float limitX = room.GetHalfWidth() - margin;
			float limitZ = room.GetHalfDepth() - margin;
			if (playerPos.x < -limitX) playerPos.x = -limitX;
			if (playerPos.x >  limitX) playerPos.x =  limitX;
			if (playerPos.z < -limitX) playerPos.z = -limitX;
			if (playerPos.z >  limitX) playerPos.z =  limitX;

			// 注視点を計算してカメラをセット
			VECTOR lookDir = VGet(
				sinf(yaw) * cosf(pitch),
				sinf(pitch),
				cosf(yaw) * cosf(pitch)
				);

			VECTOR targetPos = VAdd(playerPos, VScale(lookDir, 100.0f));
			SetCameraPositionAndTarget_UpVecY(playerPos, targetPos);

			//部屋を描画
			room.Draw();

			// ガイドを表示
			SetUseLighting(FALSE);
			DrawString(20, 20, "[ROOM] WASD: Move / Arrow Keys: Look / ENTER: Battle / ESC: Title",
				GetColor(255, 255, 255));

			if (CheckHitKey(KEY_INPUT_RETURN))
			{
				currentScene = SCENE_GAME;
			}
			else if (CheckHitKey(KEY_INPUT_ESCAPE))
			{
				currentScene = SCENE_TITLE;
			}
		}
		else if (currentScene == SCENE_GAME)
		{
			// ゲーム本編画面(仮)
			SetCameraPositionAndTarget_UpVecY(VGet(0.0f, 0.0f, -500.0f), VGet(0.0f, 0.0f, 0.0f));
			skybox.Draw(); // 仮配置、タイトル→宇宙船の個人部屋みたいなの→戦闘シーン（ここはskyboxの背景で）

			//仮のゲーム画面であることを示す文字を描画
			DrawString(500, 300, "==== MAIN GAME====", GetColor(255, 255, 0));
			DrawString(460, 350, "Press ESC to return to Title", GetColor(200, 200, 200));

			//例として　ESCキーを押したらタイトルに戻るようにする
			if (CheckHitKey(KEY_INPUT_ESCAPE))
			{
				currentScene = SCENE_TITLE;
			}

		}

		ScreenFlip();
	}

	//ループを抜けてプログラムが終了するとき
	// skyboxが消滅して自動的にデストラクタ(画像の解放)が走る

	::DxLib_End();
	return 0;
}