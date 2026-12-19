#pragma once
//------------------------------------------------------------------------------
// 
// File Name:    DraggableItem.h
// Author(s):    Jackson Miller
// Date Modified: 6/11/25
// 
// Course: GAM150S25
// � 2025 DigiPen (USA) Corporation 
// 
// Header file for the DraggableItem component. Handles drag and drop functions.
// 
//------------------------------------------------------------------------------

// [!] Here's the header for DraggableItem. It's pretty standard.

#include "Component.h"
#include "vector2d.h"
#include "Transform.h"
#include "UICollider.h"
#include "Scene.h"
#include "Tile.h"


class DraggableItem : public Component
{
public:
	DraggableItem(Vector2D snapPosition = Vector2D(), bool doBoundsCheck = TRUE, bool pauseProof = FALSE);

	// Get functions
	Vector2D GetSnapPos() const;
	bool GetBoundsCheck() const;
	Scene* GetScene() const;
	Tile* GetTileHolding() const;
	bool GetLockState() const;
	bool GetLockAxis() const;

	// Set functions
	void SetSnapPos(Vector2D snapPos);
	void SetBoundsCheck(bool check);
	void SetScene(Scene* newScene);
	void SetTileHolding(Tile* oldTile, Tile* newTile);

	bool SetSliderMode();
	bool LockCoin();

	// [!] The DraggableItem also had a functional slider mode, which turned it into a UI element for menus.
	void SetSliderBounds(float xMin, float xMax);
	const float GetSliderBoundMin();
	const float GetSliderBoundMax();

	DraggableItem* Clone() override;

	void Initialize() override;

	// Update function
	void BackwardsUpdate() override;
	void Update() override;

private:
	Transform* transform;
	UICollider* uiCollider;
	Scene* scene;
	Vector2D snapPosition;
	Tile* heldBy;
	bool validTarget;
	bool doBoundsCheck;
	bool lockAxis;
	bool lockCoin;
	float slidermin;
	float slidermax;
	bool pauseProof;
};
