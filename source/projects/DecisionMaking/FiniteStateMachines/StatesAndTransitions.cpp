#include "stdafx.h"
#include "StatesAndTransitions.h"

#include "projects/Shared/NavigationColliderElement.h"
#include "projects/Movement/SteeringBehaviors/PathFollow/PathFollowSteeringBehavior.h"
// FSM TODO:

//------------
//---STATES---
//------------

//patrol state
void PatrolState::OnEnter(Blackboard* const pBlackboard)
{
	SmartAgent* pAgent = nullptr;
	pBlackboard->GetData("Agent", pAgent);

	std::vector<Vector2> patrolPath;
	pBlackboard->GetData("PatrolPath", patrolPath);

	PathFollow* pPathFollow = nullptr;
	pBlackboard->GetData("PathFollow", pPathFollow);

	assert(pAgent && !patrolPath.empty() && pPathFollow);

	pAgent->SetSteeringBehavior(pPathFollow);
	pPathFollow->SetPath(patrolPath);

	std::cout << "Enter Patrolling!" << std::endl;
}

void PatrolState::Update(Blackboard* const pBlackboard, float deltaTime)
{
	std::vector<Vector2> patrolPath;
	pBlackboard->GetData("PatrolPath", patrolPath);

	PathFollow* pPathFollow = nullptr;
	pBlackboard->GetData("PathFollow", pPathFollow);

	assert(!patrolPath.empty() && pPathFollow);
	if (pPathFollow->HasArrived())
	{
		pPathFollow->SetPath(patrolPath);
	}
	//std::cout << "Patrolling!" << std::endl;
}
//chase state
void ChaseState::OnEnter(Blackboard* const pBlackboard)
{
	SmartAgent* pAgent = nullptr;
	Pursuit* pPursuit = nullptr;
	SteeringAgent* pTarget = nullptr;
	pBlackboard->GetData("TargetAgent", pTarget);
	pBlackboard->GetData("Agent", pAgent);
	pBlackboard->GetData("ChasePursuit", pPursuit);
	
	assert(pAgent && pPursuit);

	pAgent->SetSteeringBehavior(pPursuit);
	pPursuit->SetTarget(pTarget->GetPosition());

	std::cout << "Enter Chasing!" << std::endl;
}

void ChaseState::Update(Blackboard* const pBlackboard, float deltaTime)
{
	SteeringAgent* pTarget = nullptr;
	Pursuit* pPursuit = nullptr;
	pBlackboard->GetData("TargetAgent", pTarget);
	pBlackboard->GetData("ChasePursuit", pPursuit);
	Vector2 lastPos{};
	pBlackboard->GetData("LastSeenPos", lastPos);

	assert(pTarget && pPursuit);
	
	pPursuit->SetTarget(pTarget->GetPosition());
	pPursuit->CalculateSteering(deltaTime, pTarget);
	
	
	//std::cout << "Chasing!" << std::endl;
}
//Search State
void SearchState::OnEnter(Blackboard* const pBlackboard)
{
	SmartAgent* pAgent = nullptr;
	Wander* pWander = nullptr;
	Seek* pSeek = nullptr;

	pBlackboard->GetData("Agent", pAgent);
	pWander = pAgent->GetWanderBehavior();
	pBlackboard->GetData("SearchWander", pWander);
	float pSearchTimer=0.f;
	pBlackboard->GetData("SearchSeek", pSeek);
	Vector2 lastPos{};
	pBlackboard->GetData("LastSeenPos", lastPos);
	bool isArrive{false};
	pBlackboard->ChangeData("IsAtLastSeenPos", isArrive);
	assert(pAgent && pWander);

	//assert(pSearchTimer);
	pAgent->SetSteeringBehavior(pSeek);
	pSeek->SetTarget(lastPos);
	
	
	std::cout << "Enter Searching!" << std::endl;
	
}

void SearchState::Update(Blackboard* const pBlackboard, float deltaTime)
{
	SmartAgent* pAgent = nullptr;
	Wander* pWander = nullptr;
	Pursuit* pPursuit = nullptr;
	float pSearchTimer{};
	
	pBlackboard->GetData("Agent", pAgent);
	pWander = pAgent->GetWanderBehavior();
	pBlackboard->GetData("SearchWander", pWander);
	pBlackboard->GetData("SearchTime", pSearchTimer);
	Vector2 lastPos{};
	pBlackboard->GetData("LastSeenPos", lastPos);
	bool isArrive{ };
	pBlackboard->GetData("IsAtLastSeenPos", isArrive);
	assert(pAgent && pWander);
	//assert(pSearchTimer);
	
	if (DistanceSquared(pAgent->GetPosition(), lastPos) <= 1 && !isArrive)
	{
		isArrive = true;
		pBlackboard->ChangeData("IsAtLastSeenPos", isArrive);
		std::cout << "got to last position!" << std::endl;
	}

	if(isArrive)
	{
		pAgent->SetSteeringBehavior(pWander);
		pWander->CalculateSteering(deltaTime, pAgent);
		pSearchTimer += deltaTime;
		pBlackboard->ChangeData("SearchTime", pSearchTimer);
		std::cout << pSearchTimer << std::endl;
	}
	
	
}

//-----------------
//---TRANSITIONS---
//-----------------

bool IsTargetVisible::Evaluate(Blackboard* const pBlackboard) const
{
	SmartAgent* pAgent = nullptr;
	pBlackboard->GetData("Agent", pAgent);
	SteeringAgent* pTargetAgent = nullptr;
	pBlackboard->GetData("TargetAgent", pTargetAgent);
	float detectionRadius{};
	pBlackboard->GetData("DetectionRadius", detectionRadius);

	assert(pAgent && pTargetAgent && detectionRadius);

	return pAgent->IsInFieldOfView(pTargetAgent->GetPosition()) &&
		pAgent->HasLineOfSight(pTargetAgent->GetPosition());

	pAgent->HasLineOfSight(pTargetAgent->GetPosition());

}

bool IsTargetNotVisible::Evaluate(Blackboard* const pBlackboard) const
{
	SmartAgent* pAgent = nullptr;
	pBlackboard->GetData("Agent", pAgent);
	SteeringAgent* pTargetAgent = nullptr;
	pBlackboard->GetData("TargetAgent", pTargetAgent);
	float detectionRadius{};
	pBlackboard->GetData("DetectionRadius", detectionRadius);
	Vector2 lastPos{};
	pBlackboard->GetData("LastSeenPos", lastPos);

	assert(pAgent && pTargetAgent);

	
	// Check if target is NOT visible within the FOV and no LOS
	if (!pAgent->IsInFieldOfView(pTargetAgent->GetPosition()) &&
		!pAgent->HasLineOfSight(pTargetAgent->GetPosition()))
	{
		lastPos = pTargetAgent->GetPosition();
		pBlackboard->ChangeData("LastSeenPos", lastPos);
		return true;
	}
	else
	{
		return false;
	}
}

bool IsSearchingTooLong::Evaluate(Blackboard* const pBlackboard) const
{
	float pSearchTimer{};
	float pMaxSearchTimer{};
	pBlackboard->GetData("SearchTime", pSearchTimer);
	pBlackboard->GetData("MaxSearchTime", pMaxSearchTimer);
	
	//assert(pSearchTimer && pMaxSearchTimer);

	if(pSearchTimer >= pMaxSearchTimer)
	{
		pSearchTimer = 0.f;
		pBlackboard->ChangeData("SearchTime", pSearchTimer);
		return true;
	}
	else
		return false;
}
