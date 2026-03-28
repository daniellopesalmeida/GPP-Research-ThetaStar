#include "stdafx.h"
#include "SmartAgent.h"

SmartAgent::SmartAgent(float radius)
	: SteeringAgent(radius)
{
	m_pWander = new Wander();
	m_pSeek = new Seek();
}

SmartAgent::~SmartAgent()
{
	SAFE_DELETE(m_pDecisionMaking);
	SAFE_DELETE(m_pWander);
	SAFE_DELETE(m_pSeek);
}

void SmartAgent::Update(float dt)
{
	if (m_pDecisionMaking)
		m_pDecisionMaking->Update(dt);

	SteeringAgent::Update(dt);
}

void SmartAgent::Render(float dt)
{
	SteeringAgent::Render(dt);
	RenderFOVFilled();
}

void SmartAgent::SetDecisionMaking(Elite::IDecisionMaking* const decisionMakingStructure)
{
	SAFE_DELETE(m_pDecisionMaking); // Delete if needed
	m_pDecisionMaking = decisionMakingStructure;
}

Wander* SmartAgent::GetWanderBehavior() const
{
	return m_pWander;
}

Seek* SmartAgent::GetSeekBehavior() const
{
	return m_pSeek;
}

bool SmartAgent::HasLineOfSight(const Elite::Vector2& pos) const
{
	ClosestRaycastCallback closestCallback = ClosestRaycastCallback();
	PHYSICSWORLD->Raycast(&closestCallback, GetPosition(), pos);

	return closestCallback.GetClosestPoint().vHitShapePoints.empty();
}

bool SmartAgent::IsInFieldOfView(const Elite::Vector2& pos) const
{
	Elite::Vector2 toTarget = pos - GetPosition();
	float distance = toTarget.Magnitude();

	if (distance > m_ViewDistance)
		return false;

	Elite::Vector2 forward = GetDirection();
	Elite::Vector2 toTargetNormalized = toTarget.GetNormalized();

	float cosAngle = Elite::Dot(forward, toTargetNormalized);
	float cosHalfFOV = cosf(Elite::ToRadians(m_ViewAngleDeg * 0.5f));

	return cosAngle > cosHalfFOV;
}

void SmartAgent::RenderFOVFilled()
{
	Elite::Vector2 pos = GetPosition();
	Elite::Vector2 forward = GetDirection();
	float radius = m_ViewDistance;
	float halfFOVRad = Elite::ToRadians(m_ViewAngleDeg * 0.5f);
	float forwardAngle = atan2f(forward.y, forward.x);

	int numSegments = 20;
	std::vector<Elite::Vector2> vertices;
	vertices.reserve(numSegments + 2);

	vertices.push_back(pos); //center point

	for (int i = 0; i <= numSegments; ++i)
	{
		float angle = forwardAngle - halfFOVRad + (i / (float)numSegments) * (2 * halfFOVRad);
		Elite::Vector2 point = pos + Elite::Vector2(cosf(angle), sinf(angle)) * radius;
		vertices.push_back(point);
	}

	Elite::Color fillColor(1.f, 1.f, 0.f, 0.15f);
	float depth = DEBUGRENDERER2D->NextDepthSlice();

	DEBUGRENDERER2D->DrawSolidPolygon(vertices.data(), static_cast<int>(vertices.size()), fillColor, depth, true);
}
