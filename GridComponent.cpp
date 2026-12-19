//------------------------------------------------------------------------------
// 
// File Name:    GridComponent.cpp
// Author(s):    Jackson Miller
// Date Last Modified: 2/4/25
// 
// Course: GAM150S25
// © 2025 DigiPen (USA) Corporation 
// 
// A component that will generate a X by Y grid with the transform origin being the top left point of the entire thing.
// 
//------------------------------------------------------------------------------

// [!] This is a class used in my first-year project that made it to steam, What The Flip?!
// [!] This game was made in a custom engine.
// [!] For this project, we needed a grid to hold coins that we would then flip.
// [!] My Solution to this was to make a component that generates the entire grid by spawning multiple Tile objects at once.
// [!] It is also important to note that the graphics framework for this project was proprietary.

#include "GridComponent.h"
#include "Component.h"
#include "gameObject.h"
#include <vector>
#include "UICollider.h"
#include "Sprite.h"
#include "spriteSource.h"
#include "mesh.h"
#include "Scene.h"
#include <iostream>
#include "Tile.h"
#include "Random.h"

// [!] I mentioned this on DraggableItem.cpp, but this code is about two years old.
// [!] It has many mistakes, but I chose it because I think it best demonstrates my ability to adapt on the fly.
// [!] More on that below.

// [!] In hindsight, this could easily be remedied by simply generating the grid a little differently.
// [!] It ended up not mattering because we only used 5x5 grids, which are square and therefore sizing is irrelivant.
// [!] If I could go back, I would fix this.
// X is the height and Y is the width because it builds from the bottom left to top right.
GridComponent::GridComponent(int sizeX, int sizeY, int tileSize, Scene* thisScene) : Component("GridComponent"), sizeX(sizeX), sizeY(sizeY), tileSize(tileSize)
{
	transform = NULL;
	scene = thisScene;
}

void GridComponent::Initialize()
{
	transform = GetOwner()->GetComponent<Transform>();
	if(scene)
		this->GridGenerate();
}

int GridComponent::GridGetSizeX() const
{
	return sizeX;
}

int GridComponent::GridGetSizeY() const
{
	return sizeY;
}

int GridComponent::GridGetTileSize() const
{
	return tileSize;
}

void GridComponent::GridSetSizeX(int x)
{
	sizeX = x;
}

void GridComponent::GridSetSizeY(int y)
{
	sizeY = y;
}

void GridComponent::GridSetTileSize(int ts)
{
	tileSize = ts;
}

//Used to generate a grid based on sizeX, sizeY, and tileSize
void GridComponent::GridGenerate()
{
	// Create a row vector just for ease of use.
	std::vector<GameObject*> row;
	// Nested for loop to make the grid.
	for (int i = 0; i < sizeX; i++)
	{
		for (int j = 0; j < sizeY; j++) {
			// Create a tile and add the components we need on it.
			// Gonna be real the math here makes no sense but it makes the grid look/work properly.
			// Due to the coding of this, it builds from BOTTOM LEFT to TOP RIGHT.
			GameObject* tile = new GameObject("tile " + std::to_string(i) + " " + std::to_string(j));
			Vector2D pos = { transform->GetPosition().x + (float)tileSize * i, transform->GetPosition().y + (float)tileSize * j };
			tile->AddComponent(new Transform(pos, Vector2D(1, 1), 00.0f));
			tile->AddComponent(new RectangleUICollider(Vector2D((float)tileSize, (float)tileSize)));
			tile->AddComponent(new Sprite(new SpriteSource(1, 1, DGL_Graphics_LoadTexture("assets/gridSquare.png")), CreateSquareMesh(Vector2D(), tileSize, tileSize, { 0.5f,0,0,1 }), 1));
			tile->AddComponent(new Tile(i, j));
			scene->GetObjectManager().AddGameObject(tile);
			GameObject* tileLockIcon = new GameObject("tile " + std::to_string(i) + " " + std::to_string(j) + " lock icon");
			tileLockIcon->AddComponent(new Transform({1000000, 1000000}, Vector2D(1, 1), 00.0f));
			tileLockIcon->AddComponent(new Sprite(new SpriteSource(1, 1, DGL_Graphics_LoadTexture("assets/lockIcon_locked.png")), CreateSquareMesh(Vector2D(), tileSize, tileSize, { 0,0,0,1 }), 1.0f, 0, 10));
			scene->GetObjectManager().AddGameObject(tileLockIcon);
			tile->GetComponent<Tile>()->setLockImage(tileLockIcon);
			row.push_back(tile);
		}
		// add the row to the tiles list and clear the row for re-use.
		tiles.push_back(row);
		row.clear();
	}
}

// Gets a tile from the coordinates provided (goes from 0 to size-1)
GameObject* GridComponent::TileGetFromPos(int x, int y)
{
	return tiles[x][y];
}

GridComponent* GridComponent::Clone()
{
	GridComponent* gridComponent = new GridComponent(this->sizeX, this->sizeY, this->tileSize, this->scene);
	return gridComponent;
}

// [!] This function was added in response to playtest feedback. The grid used to just be spawned in and that was it.
// [!] Players found this lack of variance boring.
// [!] In response to that, I added a feature that causes the grid to lock a random number of tiles every time it is generated.
// [!] (Biasing a few towards the center for a better spread.)
void GridComponent::DisableSpaces(int spaces)
{
	spaces += 1;
	std::vector<std::vector<int>> locked;
	if (spaces - 2 >= 0)
	{
		// [!] The locks are placed pseudo-randomly. 2 are always placed on the center tiles of the 5x5 grid.
		// [!] This was done to prevent all the locks from generating on the edges and making the game too easy.
		spaces = spaces - 2;
		for (int i = 0; i < 2; i++)
		{
			std::vector<int> arr;
			arr.push_back(Random::GenerateRandInt(1, 3));
			arr.push_back(Random::GenerateRandInt(1, 3));
			locked.push_back(arr);
		}
	}
	for (int i = 0; i < spaces; i++)
	{
		std::vector<int> arr;
		arr.push_back(Random::GenerateRandInt(0, 4));
		arr.push_back(Random::GenerateRandInt(0, 4));
		locked.push_back(arr);
	}

	for (int it = 0; it < (locked.size() - 1); it++)
	{
		int sw = locked[it][0];
		TileGetFromPos(locked[it][0], locked[it][1])->GetComponent<Tile>()->setFlipState(true);
	}
}