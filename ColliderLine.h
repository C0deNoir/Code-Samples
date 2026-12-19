#pragma once
//------------------------------------------------------------------------------
// 
// File Name:    ColliderLine.h
// Author(s):    Jackson Miller
// Date Modified: 10/16/25
// 
// Course: GAM200F25
// � 2025 DigiPen (USA) Corporation 
// 
// Declaration of the ColliderLine class.
// 
//------------------------------------------------------------------------------

// [!] Here's the header for ColliderLine. It's pretty standard.

#include <string>
#include "Collider.h"
#include "../../Vertex.h"
#include <vector>
#include "../../Engine.h"
#include "../../GraphicsSystem.h"
#include "../../Entity.h"
#include <cmath>
#include <algorithm> 
#include <random>    
#define _USE_MATH_DEFINES
#include <math.h>

// [!] This was for a compiler feature a teammate made.
#pragma region COMPONENT AREA
class ColliderLine : public Collider
{
public:
	// Constructor and Deconstructor
	ColliderLine(std::vector<Vector2D> _vertices = std::vector<Vector2D>(), Vector2D scale = Vector2D(1.0f, 1.0f), Vector2D position = Vector2D());

	~ColliderLine();

	void Initialize() override;

	void Update(float dt) override;

	void Render() override;
	void EditorRender() override;

	void ShutDown() override;

	// Getters

	Vector2D GetPosition();

	float GetDetectionRadius();

	std::vector<Vector2D> GetVertexList();

	void SetVertexList(std::vector<Vector2D> vertexList);

	std::pair<Vector2D, Vector2D> GetLatestCollision();

	void SetLatestCollision(Vector2D A, Vector2D B);

	void SetDetectionRadius(float d);

	void SetPosition(Vector2D position);

	// GL_LINE_LOOP or GL_LINES
	void SetDrawMode(int mode);

	void toggleDebugColliders(bool newState);

	void toggleDetectionRadiusShown(bool newState);

private:
	void DebugShowCollider() override;

	void CalculateCenter();

	float CalculateRadius();

	// used for positioning the collider
	Vector2D relativePos;

	// Width/Height of the collider
	Vector2D scale;

	// Centerpoint of the collection of lines (used for debug drawing the radius);
	Vector2D centerpoint;

	float detectionRadius;

	bool showColliderDebug;

	unsigned int VAO, VBO;

	std::vector<Vector2D> vertices;

	std::vector<Vector2D> detectionRadiusPoints;

	int detectionRadiusSegments;

	bool showDetectionRadius;

	int drawMode;

	std::pair<Vector2D, Vector2D> latestCollision;
};
#pragma endregion COMPONENT AREA
