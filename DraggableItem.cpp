//------------------------------------------------------------------------------
// 
// File Name:    DraggableItem.cpp
// Author(s):    Jackson Miller
// Date Last Modified: 3/10/25
// 
// Course: GAM150S25
// © 2025 DigiPen (USA) Corporation 
// 
// Stick this component to something and it'll be dragged around when you use the mouse.
// 
//------------------------------------------------------------------------------

// [!] This is a class used in my first-year project that made it to steam, What The Flip?!
// [!] This game was made in a custom engine.
// [!] For this project, we needed objects that could be freely moved and dropped on a grid.
// [!] My Solution to this was to make a component that simply allows anything it's attached to, to be moved by the player's mouse.
// [!] It is also important to note that the graphics framework for this project was proprietary.

#include "DraggableItem.h"
#include "Transform.h"
#include "DGL.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "Component.h"
#include "gameObject.h"
#include "UICollider.h"
#include "Scene.h"
#include <iostream>
#include "gridComponent.h"
#include "coin.h"
#include "sceneManager.h"
#include "Tile.h"
#include "GlobalAudio.h"
#include "GlobalData.h"


// [!] This code is almost two years old. I like to think i've grown as a programmer.
// [!] I know now that a lot of the things done in this file are not good C++ practices.
// [!] That being said, I do think it's a testiment to the fact that even bad code can ship.
// [!] (If it works, sometimes you have to do what you gotta do.) 
DraggableItem::DraggableItem(Vector2D snapPosition, bool doBoundsCheck, bool pauseProof) : Component("DraggableItem"), snapPosition(snapPosition), 
	doBoundsCheck(doBoundsCheck), pauseProof(pauseProof), validTarget(false), lockCoin(false)
{
	transform = NULL;
	uiCollider = NULL;
	heldBy = NULL;
	scene = nullptr;
	lockAxis = false;
	slidermin = 0.0f;
	slidermax = 0.0f;
}

void DraggableItem::Initialize()
{
	transform = GetOwner()->GetComponent<Transform>();
	uiCollider = GetOwner()->GetComponent<UICollider>();
	scene = SceneManager::currentScene;
}

Vector2D DraggableItem::GetSnapPos() const
{
	return snapPosition;
}

bool DraggableItem::GetBoundsCheck() const
{
	return doBoundsCheck;
}

Scene* DraggableItem::GetScene() const
{
	return scene;
}

Tile* DraggableItem::GetTileHolding() const
{
	return heldBy;
}

bool DraggableItem::GetLockState() const
{
	return lockCoin;
}

bool DraggableItem::GetLockAxis() const
{
	return lockAxis;
}

void DraggableItem::SetSnapPos(Vector2D snapPos)
{
	snapPosition = snapPos;
}

void DraggableItem::SetBoundsCheck(bool check)
{
	doBoundsCheck = check;
}

void DraggableItem::SetScene(Scene* newScene)
{
	scene = newScene;
}

void DraggableItem::SetTileHolding(Tile* oldTile, Tile* newTile)
{
	if (lockAxis)
		return;
	if (newTile != NULL)
	{
		heldBy = newTile;
		snapPosition = heldBy->GetOwner()->GetComponent<Transform>()->GetPosition();
		validTarget = true;
	}
	if (oldTile != NULL)
	{
		oldTile->setHeldItem(NULL);
	}
	if(scene)
		scene->SetObjectHeld(NULL);
}

// [!] This is bad design, but draggableItem also doubled as a slider for UI.
// [!] Most of the functionality was the same, ideally this would be a subclass, not built into the main class.
bool DraggableItem::SetSliderMode()
{
	if (lockAxis)
	{
		lockAxis = false;
	}
	else
	{
		lockAxis = true;
	}
	return lockAxis;
}

// Locks the item so draggableItem doesn't work.
bool DraggableItem::LockCoin()
{
	if (lockCoin)
	{
		lockCoin = false;
	}
	else
	{
		lockCoin = true;
	}
	return lockCoin;
}

void DraggableItem::SetSliderBounds(float xMin, float xMax)
{
	if (lockAxis)
	{
		slidermin = xMin;
		slidermax = xMax;
	}
}

const float DraggableItem::GetSliderBoundMin()
{
	return slidermin;
}

const float DraggableItem::GetSliderBoundMax()
{
	return slidermax;
}

DraggableItem* DraggableItem::Clone() 
{
	DraggableItem* draggableItem = new DraggableItem(this->snapPosition, this->doBoundsCheck);
	return draggableItem;
}

// [!] BackwardsUpdate occurs before update, and it happens in reverse update order.
void DraggableItem::BackwardsUpdate()
{

	if (GetKeyState(VK_LBUTTON) < 0 && !lockCoin && ((!globalData.pause && !pauseProof) || pauseProof))
	{
		// If the mouse button is down on this frame we get the mouse position.
		DGL_Vec2 mousePos = DGL_Input_GetMousePosition();
		float scaleX = (float)DGL_Window_GetSize().x / globalData.targetRes.x;
		float scaleY = (float)DGL_Window_GetSize().y / globalData.targetRes.y;

		std::cout << mousePos.x << " " << mousePos.y << std::endl;

		mousePos = DGL_Camera_ScreenCoordToWorld(&mousePos);

		mousePos.x /= scaleX;
		mousePos.y /= scaleY;
		
		// Check to see if we've run a bounds check yet for this pickup.
		if (doBoundsCheck)
		{
			// This is bounds check code using UICollider.
			if (uiCollider->IsMouseColliding() && scene->GetObjectHeld() == NULL)
			{
				if (lockAxis)
				{
					Vector2D newPos = transform->GetPosition();
					newPos.x = mousePos.x;
					transform->SetPosition(Vector2D::Vector2D(newPos));
				}
				else
				{
					snapPosition = transform->GetPosition();
					transform->SetPosition(Vector2D::Vector2D(mousePos.x, mousePos.y));
				}
				doBoundsCheck = FALSE;
				if (!lockAxis)
				{
					scene->SetObjectHeld(GetOwner());
					transform->SetScale(transform->GetScale() * 1.2f);
					GetOwner()->GetComponent<Sprite>()->setzLayer(200);
				}
				if (GetOwner()->GetName() == "Coin") {
					globalAudio.sounds.PlayRandomClipOnce(globalAudio.sounds.GetClips("coinPickUp", "coinPickUp")); //Clink!
				}
			}
		}
		else
		{
			// If we've already confirmed we're within bounds, skip the bounds check.
			if (lockAxis)
			{
				Vector2D newPos = transform->GetPosition();
				newPos.x = mousePos.x;
				if (newPos.x < slidermin)
				{
					newPos.x = slidermin;
				}
				if (newPos.x > slidermax)
				{
					newPos.x = slidermax;
				}
				transform->SetPosition(Vector2D::Vector2D(newPos));
			}
			else
				transform->SetPosition(Vector2D::Vector2D(mousePos.x, mousePos.y));
		}
	}
	else
	{
		this->doBoundsCheck = TRUE;
	}
}

// [!] As mentioned above, this function occurs after BackwardsUpdate.
void DraggableItem::Update()
{
	// Snaps all draggable items back to thier snapPos
	if(!lockAxis)
		transform->SetPosition(snapPosition);
	// If the current object we're holding is this object and last frame we ended a move.
	if (!DGL_Window_HasFocus())
	{
		validTarget = false;
	}
	if (scene->GetObjectHeld() == this->GetOwner() && doBoundsCheck)
	{
		// Check to see if where we stopped was a valid target.
		if (!validTarget)
		{
			// If it wasn't, clear the held item so we don't break everything.
			scene->SetObjectHeld(NULL);
			transform->SetScale(transform->GetScale() * (1 / 1.2f));
			if(!lockAxis)
				GetOwner()->GetComponent<Sprite>()->setzLayer(10);
		}
		else
		{
			validTarget = false;
		}
	}
}
