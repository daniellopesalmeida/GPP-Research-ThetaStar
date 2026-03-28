#include "stdafx.h"
#include "FlockingSteeringBehaviors.h"
#include "Flock.h"
#include "../SteeringAgent.h"
#include "../SteeringHelpers.h"


//*******************
//COHESION (FLOCKING)
SteeringOutput Cohesion::CalculateSteering(float deltaT, SteeringAgent* const pAgent)
{
	const Elite::Vector2 avgPos{ m_pFlock->GetAverageNeighborPos() };
	m_Target.Position = avgPos;
	SteeringOutput steering{ Seek::CalculateSteering(deltaT,pAgent) };

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawPoint(m_Target.Position, 5.0f, Elite::Color(0.0f, 0.67f, 1.0f), 0.0f);
	}

	return steering;
}

//*********************
//SEPARATION (FLOCKING)
SteeringOutput Separation::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	const std::vector<SteeringAgent*> neighbors{ m_pFlock->GetNeighbors() };
	const int neighborNr{ m_pFlock->GetNrOfNeighbors() };

	Elite::Vector2 totalInverseDistance{};
	for (int neighborIdx{}; neighborIdx < neighborNr; neighborIdx++)
	{
		// Get the distance to the neighbor
		const float distanceSqr{ (pAgent->GetPosition() - neighbors[neighborIdx]->GetPosition()).MagnitudeSquared() };

		// Get the inverse proportional magnitude vector
		const Elite::Vector2 inverseDistance{ (pAgent->GetPosition() - neighbors[neighborIdx]->GetPosition()) / distanceSqr };

		// Add the inverse proportional magnitude vector to the average vector
		totalInverseDistance += inverseDistance;
	}
	totalInverseDistance /= float(neighborNr);

	// Set the target to position + offset
	m_Target.Position = pAgent->GetPosition() + totalInverseDistance;
	SteeringOutput steering{ Seek::CalculateSteering(deltaT, pAgent) };

	return steering;
}

//*************************
//VELOCITY MATCH (FLOCKING)

SteeringOutput VelocityMatch::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	const Elite::Vector2 avgVelocity{ m_pFlock->GetAverageNeighborVelocity() };
	m_Target.Position = pAgent->GetPosition() + avgVelocity;

	SteeringOutput steering{ Seek::CalculateSteering(deltaT, pAgent) };

	return steering;
}
