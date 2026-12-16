#pragma once
/*
* 使用素材URL↓
*
*
*
*
*/
#include "DxLib.h"

//タイトル画面のUIやロジックを管理するクラス
class TitleScene
{
private:
	int fontHHandle; //タイトル用などのフォント(必要に応じて)

public:
	TitleScene()
	{
		// フォントの作成や初期化があればあここで行う
	}

	~TitleScene()
	{
		//終了の解放処理など
	}

	// 更新と描画をまとめて実行する関数
	//戻り値で「どのボタンが押されたか」をメイン側に伝えることができます
	// 0: なし、　1: ゲームスタート、　2: 終了
	int UpdateAndDraw()
	{
		int result = 0;

		// 仮タイトルロゴ(見つかったら消して)
		//　画面中央上あたりに大きく文字を表示
		DrawString(520, 150, "- Z -", GetColor(255, 255, 255));

		// ボタンの当たり判定と描画
		//STARTボタン
		if (DrawButton(490, 320, 300, 60, "GAME START",
			GetColor(40, 40, 120), GetColor(80, 80, 220)))
		{
			result = 1;	//スタートが押された
		}

		// EXILボタン
		if (DrawButton(490, 420, 300, 60, "EXIT",
			GetColor(120, 40, 40), GetColor(200, 80, 80)))
		{
			result = 2; //終了が押された
		}
		return result;
	}

private:
	// ボタン描画して、クリックされたらtrue	を返すヘルパー関数
	bool DrawButton(int x, int y, int w, int h,
		const char* text, unsigned int baseColor, unsigned int hoverColor)
	{
		int mouseX, mouseY;
		GetMousePoint(&mouseX, &mouseY);

		//マウスがボタンの範囲内にあるか
		bool isHover = (mouseX >= x && mouseX <= x + w && mouseY >= y && mouseY <= y + h);

		//ホバー中かどうかで色を切り替える
		unsigned int currentColor = isHover ? hoverColor : baseColor;

		// ボタンの背景描画
		DrawBox(x, y, x + w, y + h, currentColor, TRUE);

		// ボタンの枠線を描画
		DrawBox(x, y, x + w, y + h, GetColor(200, 200, 200), FALSE);

		//ボタンの中央付近に文字を描画
		DrawString(x + 90, y + 20, text, GetColor(255, 255, 255));

		//ホバー中で、かつ左クリックされた瞬間ならtrue
		if (isHover && (GetMouseInput() & MOUSE_INPUT_LEFT))
		{
			return true;
		}

		return false;

	}
};