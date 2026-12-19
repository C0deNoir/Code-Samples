#pragma once
//------------------------------------------------------------------------------
// 
// File Name:    GridComponent.h
// Author(s):    Jackson Miller
// Date Modified: 2/4/25
// 
// Course: GAM150S25
// � 2025 DigiPen (USA) Corporation 
// 
// Header file for the grid component. Details can be found in the cpp file.
// 
//------------------------------------------------------------------------------

// [!] Here's the header for GridComponent. It's pretty standard.

#include "Component.h"
#include "vector2d.h"
#include "Transform.h"
#include "Tile.h"
#include <vector>
#include "gameObject.h"
#include "Scene.h"

class GridComponent : public Component
{
public:
	GridComponent(int sizeX = 1, int sizeY = 1, int tileSize = 1, Scene *thisScene=NULL);

	void Initialize() override;
	
	//Size gets
	int GridGetSizeX() const;
	int GridGetSizeY() const;
	int GridGetTileSize() const;

	//Size sets
	void GridSetSizeX(int x);
	void GridSetSizeY(int y);
	void GridSetTileSize(int ts);

	void GridGenerate();
	GameObject* TileGetFromPos(int x, int y);

	GridComponent* Clone() override;

	void DisableSpaces(int spaces);

private:
	// [!] This game did not have any form of serialization (due to being a 1st year project)
	// [!] So we had to hard-code a lot of these values in.
	int sizeX;
	int sizeY;
	int tileSize;
	std::vector<std::vector<GameObject*>> tiles; //2D vector of tiles (tile grid)
	Transform* transform;
	Scene* scene;
};