//Precompiled Header [ALWAYS ON TOP IN CPP]
#include "stdafx.h"

//Includes
#include "SteeringBehaviors.h"
#include "../SteeringAgent.h"
#include "../Obstacle.h"
#include "framework\EliteMath\EMatrix2x3.h"
#include <limits>

//SEEK
//****
SteeringOutput Seek::CalculateSteering(float deltaT, SteeringAgent* const pAgent)
{
	SteeringOutput steering = {};

	steering.LinearVelocity = m_Target.Position - pAgent->GetPosition();
	steering.LinearVelocity.Normalize();
	steering.LinearVelocity *= pAgent->GetMaxLinearSpeed();

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawDirection(pAgent->GetPosition(), steering.LinearVelocity,
			5.f, Elite::Color(0, 1, 0, 0.5f), 0.4f);
	}

	return steering;
}

//Arrive
//ARRIVE
//****
SteeringOutput Arrive::CalculateSteering(float deltaT, SteeringAgent* const pAgent)
{
	SteeringOutput steering = {};

	steering.LinearVelocity = m_Target.Position - pAgent->GetPosition();
	const float distance = steering.LinearVelocity.Normalize() - m_TargetRadius;

	if (distance < m_SlowRadius)
	{
		steering.LinearVelocity *= pAgent->GetMaxLinearSpeed() * (distance / (m_SlowRadius+ m_TargetRadius));

	}
	else steering.LinearVelocity *= pAgent->GetMaxLinearSpeed();

	if (pAgent->GetDebugRenderingEnabled())
	{
		const Elite::Vector2 pos = pAgent->GetPosition();
		DEBUGRENDERER2D->DrawCircle(pos, m_SlowRadius, Elite::Color(0.f,0.f, 1.f, 0.5f),
			0.7f);
		DEBUGRENDERER2D->DrawCircle(pos, m_TargetRadius, Elite::Color(1.f, 0.25f, 0.f, 0.5f),
			0.7f);
		DEBUGRENDERER2D->DrawDirection(pos, steering.LinearVelocity, steering.LinearVelocity.Magnitude(),
			Elite::Color(0.f, 1.f, 0.f, 0.5f), 0.4f);
	}

	return steering;
}

//Flee
//****
SteeringOutput Flee::CalculateSteering(float deltaT, SteeringAgent* const pAgent)
{
	SteeringOutput steering = {};

	steering.LinearVelocity = pAgent->GetPosition()-m_Target.Position;
	steering.LinearVelocity.Normalize();
	steering.LinearVelocity *= pAgent->GetMaxLinearSpeed();

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawDirection(pAgent->GetPosition(), steering.LinearVelocity,
			5.f, Elite::Color(0, 1, 0, 0.5f), 0.4f);
	}

	return steering;
}
//Face
//****
SteeringOutput Face::CalculateSteering(float deltaT, SteeringAgent* const pAgent)
{
    SteeringOutput steering = {};
    pAgent->SetAutoOrient(false);

    // Calculate the direction between the agent and the target
    Elite::Vector2 direction = m_Target.Position - pAgent->GetPosition();
    direction.Normalize();
	// Calculate the current direction
	Elite::Vector2 currentDir = Elite::Vector2(cos(pAgent->GetRotation()), sin(pAgent->GetRotation()));
	currentDir.Normalize();

	float x = currentDir.Dot(direction);
	float y = currentDir.Cross(direction);
	float angle= atan2(y, x);
	float angleStop = 0.1f;

	if (abs(angle) < angleStop)
	{
		steering.AngularVelocity = 0.f;
	}
	else
	{
		if (angle < 0)
		{
			steering.AngularVelocity = -pAgent->GetMaxAngularSpeed();
		}
		else
		{
			steering.AngularVelocity = pAgent->GetMaxAngularSpeed();
		}
	}


    //// Calculate the angle to the target
    //float targetAngle = atan2(direction.y, direction.x);
    //float currentAngle = pAgent->GetRotation();
	//
    //// Calculate the shortest angle difference
    //float angleDifference = targetAngle - currentAngle;
    //if (angleDifference > M_PI)
    //    angleDifference -= 2 * M_PI;
    //else if (angleDifference < -M_PI)
    //    angleDifference += 2 * M_PI;
	//
    //// Set the angular velocity to rotate towards the target
    //steering.AngularVelocity = angleDifference > 0 ? pAgent->GetMaxAngularSpeed() : -pAgent->GetMaxAngularSpeed();

    if (pAgent->GetDebugRenderingEnabled())
    {
        DEBUGRENDERER2D->DrawDirection(pAgent->GetPosition(), currentDir,
            5.f, Elite::Color(0, 1, 0, 0.5f), 0.4f);
    }

    return steering;
}

//Pursuit
//****
SteeringOutput Pursuit::CalculateSteering(float deltaT, SteeringAgent* const pAgent)
{
    SteeringOutput steering = {};

    // Calculate the distance to the target
    Elite::Vector2 toTarget = m_Target.Position - pAgent->GetPosition();
    float distance = toTarget.Magnitude();
	
    // Calculate the future position of the target
    float speed = pAgent->GetMaxLinearSpeed();
	float predictionTime;
	if (speed > 0)
	{
		predictionTime = distance / speed;
	}
	else
	{
		predictionTime = 0.f;
	}
    Elite::Vector2 futurePosition = m_Target.Position + (m_Target.LinearVelocity * predictionTime);
	
    // Seek the future position
    steering.LinearVelocity = futurePosition - pAgent->GetPosition();
    steering.LinearVelocity.Normalize();
    steering.LinearVelocity *= speed;
	
    if (pAgent->GetDebugRenderingEnabled())
    {
        DEBUGRENDERER2D->DrawDirection(pAgent->GetPosition(), steering.LinearVelocity,
            5.f, Elite::Color(0, 1, 0, 0.5f), 0.4f);
		
    }

    return steering;
}

//Evade
//****
SteeringOutput Evade::CalculateSteering(float deltaT, SteeringAgent* const pAgent)
{
	SteeringOutput steering = {};

	
	//const float evadeRadius = 10.0f; 

	Elite::Vector2 toTarget = m_Target.Position - pAgent->GetPosition();
	float distance = toTarget.Magnitude();

	if (distance < m_Radius)
	{
		//set  active to false

		float speed = pAgent->GetMaxLinearSpeed();
		float predictionTime;
		if (speed > 0)
		{
			predictionTime = distance / speed;
		}
		else
		{
			predictionTime = 0.f;
		}

		Elite::Vector2 futurePosition = m_Target.Position + (m_Target.LinearVelocity * predictionTime);

		steering.LinearVelocity = pAgent->GetPosition() - futurePosition;
		steering.LinearVelocity.Normalize();
		steering.LinearVelocity *= speed;

		
	}
	else
	{
		steering.LinearVelocity = { 0.f, 0.f };
		steering.IsValid = false;
	}

	
	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawDirection(pAgent->GetPosition(), steering.LinearVelocity,
			5.f, Elite::Color(1, 0, 0, 0.5f), 0.4f);
		DEBUGRENDERER2D->DrawCircle(pAgent->GetPosition(), m_Radius, Elite::Color(1, 0, 0, 0.5f), 0.7f);
	}
	return steering;
}

//Wander
//****
SteeringOutput Wander::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	float minAngle = -m_MaxAngleChange;
	float maxAngle = m_MaxAngleChange;
	float range = maxAngle - minAngle;
	float randomFloat=(range * (float(rand()) / RAND_MAX)) + minAngle;

	m_WanderAngle += randomFloat;

	const Elite::Vector2 currentDir{ pAgent->GetDirection() };

	m_Target.Position = { pAgent->GetPosition() + (currentDir * m_OffsetDistance)
		+ (Elite::Vector2{ cosf(m_WanderAngle),sinf(m_WanderAngle) } * m_Radius) };

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawDirection(pAgent->GetPosition(), pAgent->GetLinearVelocity(), 5, { 0,1,0 });
		DEBUGRENDERER2D->DrawPoint(m_Target.Position, 5.f, { 0,0,1 });
		DEBUGRENDERER2D->DrawCircle(pAgent->GetPosition() + (currentDir * m_OffsetDistance), m_Radius, { 1,0,0 }, 0);
	}

	return Seek::CalculateSteering(deltaT, pAgent);
}
