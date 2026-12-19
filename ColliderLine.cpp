//------------------------------------------------------------------------------
// 
// File Name:    ColliderLine.cpp
// Author(s):    Jackson Miller
// Date Last Modified: 2/8/26
// 
// Course: GAM200F25
// � 2025 DigiPen (USA) Corporation 
// 
// Implementation of the ColliderLine class.
// 
//------------------------------------------------------------------------------

// [!] This is a class used in my second-year project, Instellation.
// [!] This game had a LOT of line colliders. Running them all the time would be a very expensive endeavor.
// [!] To compensate, we made the colliders make a very simple radius check before doing any complicated math.
// [!] However, these are line colliders. How do you calculate the radius of an arbitrary set of lines?
// [!] The answer I came to was pretty simple, but elegant.


// [!] Header not provided here, there's not a lot to see in it.
#include "ColliderLine.h"

#include <tuple>

using std::tuple;

ColliderLine::ColliderLine(std::vector<Vector2D> _vertices, Vector2D scale, Vector2D position) : Collider(line), 
vertices(_vertices), scale(scale), relativePos(position), showColliderDebug(false), 
detectionRadiusSegments(15), showDetectionRadius(false), drawMode(GL_LINES)
{
	// [!] Throughout this file, you may notice some "sub-optimal" things such as the line below.
	// [!] (Not being included in the initializer list)
	// [!] Keep in mind that this code was written in a custom engine. There was a lot of jank that happened.
	// [!] This was one such instance. It unfortunately had to be this way.
	Component::name = "ColliderLine";
}

ColliderLine::~ColliderLine()
{
}

Vector2D ColliderLine::GetPosition()
{
	Vector2D pos = relativePos;
	return pos;
}

float ColliderLine::GetDetectionRadius()
{
	return detectionRadius;
}

std::vector<Vector2D> ColliderLine::GetVertexList()
{
	return vertices;
}

void ColliderLine::SetVertexList(std::vector<Vector2D> vertexList)
{
	vertices.clear();
	vertices.reserve(vertexList.size());
	for (auto vertex : vertexList)
	{
		vertices.push_back(vertex);
	}
}

std::pair<Vector2D, Vector2D> ColliderLine::GetLatestCollision()
{
	return latestCollision;
}

void ColliderLine::SetLatestCollision(Vector2D A, Vector2D B)
{
	latestCollision = std::pair<Vector2D, Vector2D>(A, B);
}

void ColliderLine::SetDetectionRadius(float d)
{
	detectionRadius = d;
}

void ColliderLine::Initialize()
{
	totalColliderCount++;

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vector2D), (void*)0);
	glBindVertexArray(0);
	
	CalculateCenter();
	detectionRadius = CalculateRadius();
	
	if (detectionRadiusPoints.size() == 0)
	{
		// [!] Initially, when this code was first written, I was using an inefficent, slow version of Welzl's algorithm.
		// [!] While it was cool, it didn't particularly do a good job. It took too long.
		// [!] I realized we could instead find the furthest possible distance from the center of the line's points and use that as the radius.
		// [!] Everything, by definition, must be equal to or shorter than it.
		for (int i = 0; i < detectionRadiusSegments; ++i) {
			float theta = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(detectionRadiusSegments);
			float x = detectionRadius * std::cos(theta) + centerpoint.x;
			float y = detectionRadius * std::sin(theta) + centerpoint.y;
			detectionRadiusPoints.push_back(Vector2D(x, y));
		}
	}
	glBufferData(GL_ARRAY_BUFFER, detectionRadiusPoints.size() * sizeof(Vector2D), detectionRadiusPoints.data(), GL_STATIC_DRAW);
}

void ColliderLine::Update(float dt)
{
	
}

void ColliderLine::Render()
{
	if (ShowDebugColliders)
		DebugShowCollider();
}
void ColliderLine::EditorRender()
{
	Render();
}

void ColliderLine::ShutDown()
{
	totalColliderCount--;

	glDeleteBuffers(1, &VBO);
	CheckError();
	// Unload the mesh
	glDeleteVertexArrays(1, &VAO);
	CheckError();
}

void ColliderLine::SetPosition(Vector2D position)
{
	relativePos = position;
}

void ColliderLine::SetDrawMode(int mode)
{
	drawMode = mode;
}

void ColliderLine::toggleDebugColliders(bool newState)
{
	showColliderDebug = newState;
}

void ColliderLine::toggleDetectionRadiusShown(bool newState)
{
	showDetectionRadius = newState;
}

void ColliderLine::DebugShowCollider()
{
	Vector2D tScale = GetOwner()->GetComponent<Transform>()->GetWorldScale();
	Vector2D offsetTPos = GetOwner()->GetComponent<Transform>()->GetWorldPos() + GetPosition();
	float rotation = GetOwner()->GetComponent<Transform>()->GetWorldRotation();
	GraphicsSystem::GetInstance()->DrawLines(&vertices, offsetTPos, tScale, rotation, VAO, VBO, "green", drawMode);
	if(showDetectionRadius)
		GraphicsSystem::GetInstance()->DrawLines(&detectionRadiusPoints, offsetTPos, Vector2D(1.0f, 1.0f), rotation, VAO, VBO, "red");
}

void ColliderLine::CalculateCenter()
{
	if (vertices.empty()) {
        centerpoint = Vector2D(0.0f, 0.0f);
        return;
    }
	
	float sumx = 0.f;
	float sumy = 0.f;
	for (int i = 0; i < vertices.size(); ++i)
	{
		sumx += vertices[i].x;
		sumy += vertices[i].y;
	}
	centerpoint.x = sumx / static_cast<float>(vertices.size());
	centerpoint.y = sumy / static_cast<float>(vertices.size());
}

float ColliderLine::CalculateRadius()
{
	if (vertices.empty()) {
        return 0.0f;
    }
	
	// [!] Like mentioned above, Welzl's algorithm was my first shot at this.
	// [!] This solution is much more elegant, and works just as well for a debug feature.
	float maxDistSq = 0.0f;
    for (auto vertex : vertices) {
        float dx = vertex.x - centerpoint.x;
        float dy = vertex.y - centerpoint.y;
        float distSq = (dx * dx) + (dy * dy);
        if (distSq > maxDistSq) {
            maxDistSq = distSq;
        }
    }
	
    Vector2D tScale = GetOwner()->GetComponent<Transform>()->GetWorldScale();
    float maxScale = std::max(std::abs(tScale.x), std::abs(tScale.y));

    return std::sqrt(maxDistSq) * maxScale;
}

