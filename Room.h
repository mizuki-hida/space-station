#pragma once
#include "DxLib.h"
#include "RoomU_D.h"
#include "RoomWalls.h"
#include "Bed.h"

class Room
{
private:

	float width;
	float height;
	float depth;
	
	RoomU_D floorCeiling;
	RoomWalls walls;
	Bed bed{VGet(240.0f, 0.0f, 120.0f), 110.0f, 210.0f};
public:
	Room(float w = 800.0f, float h = 360.0f, float d = 1000.0f);

	float GetFloorY() const;
	float GetHalfWidth() const;
	float GetHalfDepth() const;

	void Draw();
};