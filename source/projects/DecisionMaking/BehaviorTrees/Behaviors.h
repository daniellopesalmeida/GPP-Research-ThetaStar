/*=============================================================================*/
// Copyright 2020-2021 Elite Engine
/*=============================================================================*/
// Behaviors.h: Implementation of certain reusable behaviors for the BT version of the Agario Game
/*=============================================================================*/
#ifndef ELITE_APPLICATION_BEHAVIOR_TREE_BEHAVIORS
#define ELITE_APPLICATION_BEHAVIOR_TREE_BEHAVIORS

//-----------------------------------------------------------------
// Includes & Forward Declarations
//-----------------------------------------------------------------
#include "framework/EliteMath/EMath.h"
#include "framework/EliteAI/EliteDecisionMaking/EliteBehaviorTree/EBehaviorTree.h"
#include "projects/DecisionMaking/SmartAgent.h"
#include "projects/Movement/SteeringBehaviors/Steering/SteeringBehaviors.h"
#include "projects/Movement/SteeringBehaviors/PathFollow/PathFollowSteeringBehavior.h"

//-----------------------------------------------------------------
// Behaviors
//-----------------------------------------------------------------
// BT TODO:

namespace BT_Actions 
{
	Elite::BehaviorState PatrolState(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{ nullptr };
		std::vector<Elite::Vector2>  patrolPath;
		PathFollow* pPathFollow{nullptr};
		

		pBlackboard->GetData("Agent", pAgent);
		pBlackboard->GetData("PatrolPath", patrolPath);
		pBlackboard->GetData("PathFollow", pPathFollow);
		
		assert(pAgent && "agent not in black board");
		assert(pPathFollow && "pathFollow not set in blackboard");
		//assert(patrolPath && "no patrol path");

		
		pAgent->SetSteeringBehavior(pPathFollow);

		if (pPathFollow->HasArrived())
		{
			pPathFollow->SetPath(patrolPath);
		}
		return Elite::BehaviorState::Success;

	}

	Elite::BehaviorState ChasePlayer(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{ nullptr };
		//PathFollow* pPathFollow{ nullptr };
		SteeringAgent* pPlayer{ nullptr };
		Seek* pSeek{ nullptr };
		pBlackboard->GetData("Agent", pAgent);
		//pBlackboard->GetData("PathFollow", pPathFollow);
		pBlackboard->GetData("TargetAgent", pPlayer);
		pBlackboard->GetData("ChaseSeek", pSeek);

		assert(pAgent && "agent not in black board");
		//assert(pPathFollow && "pathFollow not set in blackboard");
		assert(pSeek && "no patrol path");
		assert(pPlayer && "player not found");
		//assert(patrolPath && "no patrol path");

		pSeek->SetTarget(pPlayer->GetPosition());
		pAgent->SetSteeringBehavior(pSeek);
		//std::cout << "Chasing PLayer " << std::endl;
		return Elite::BehaviorState::Success;

	}

	Elite::BehaviorState SetSearchData(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{ nullptr };
		SteeringAgent* pPlayer{ nullptr };
		Seek* pSeek{ nullptr };
		Elite::Vector2 lastPos{};

		pBlackboard->GetData("Agent", pAgent);
		pBlackboard->GetData("TargetAgent", pPlayer);
		pBlackboard->GetData("ChaseSeek", pSeek);
		pBlackboard->GetData("LastSeenPos", lastPos);
		assert(pAgent && "agent not in black board");

		lastPos = pPlayer->GetPosition();
		pBlackboard->ChangeData("LastSeenPos", lastPos);
		//std::cout << "agent last pos: "<< lastPos.x<<", "<<lastPos.y << std::endl;

		return Elite::BehaviorState::Success;

	}

	Elite::BehaviorState MoveLastPos(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{ nullptr };
		Seek* pSeek{ nullptr };
		Elite::Vector2 lastPos{};
		bool hasArrived{};
		pBlackboard->GetData("Agent", pAgent);
		pBlackboard->GetData("ChaseSeek", pSeek);
		pBlackboard->GetData("LastSeenPos", lastPos);
		pBlackboard->GetData("HasArrived", hasArrived);

		assert(pAgent && "agent not in black board");
		assert(pSeek && "no patrol path");
		
		if(lastPos!=Elite::ZeroVector2 && !hasArrived)
		{
			pSeek->SetTarget(lastPos);
			pAgent->SetSteeringBehavior(pSeek);
			//std::cout << "Moving to last Pos:" << lastPos.x << ", " << lastPos.y << std::endl;
			return Elite::BehaviorState::Success;
		}
		else
			return
				Elite::BehaviorState::Failure;
	}

	Elite::BehaviorState SetLastPosArrive(Elite::Blackboard* pBlackboard)
	{
		bool hasArrived{};
		pBlackboard->GetData("HasArrived", hasArrived);
		hasArrived = true;
		pBlackboard->ChangeData("HasArrived", hasArrived);

		std::cout << "Set Position arrive true\n";
		return Elite::BehaviorState::Success;
		

	}

	Elite::BehaviorState SetStartSearchTime(Elite::Blackboard* pBlackboard)
	{
		using namespace std::chrono;

		auto now = steady_clock::now();
		pBlackboard->ChangeData("SearchTimer", now);

		float nowSeconds = duration_cast<duration<float>>(now.time_since_epoch()).count();
		std::cout << "Search start time (since epoch): " << nowSeconds << " seconds\n";

		return Elite::BehaviorState::Success;
	}

	Elite::BehaviorState SearchWanderState(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{ nullptr };
		Wander* pWander{ nullptr };
		pBlackboard->GetData("Agent", pAgent);
		pBlackboard->GetData("Wander", pWander);

		if (!pBlackboard->GetData("Agent", pAgent) || !pBlackboard->GetData("Wander", pWander))
		{
			assert(pAgent && "Agent not found in blackboard");
			assert(pWander && "Wander behavior not found in blackboard");
			return Elite::BehaviorState::Failure;
		}

		pAgent->SetSteeringBehavior(pWander);
		return Elite::BehaviorState::Success;

	}
}

namespace BT_Conditions
{
	bool IsTargetVisible(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{ nullptr };
		SteeringAgent* pPlayer{ nullptr };
		float detectionRadius{};
		pBlackboard->GetData("Agent", pAgent);
		pBlackboard->GetData("TargetAgent", pPlayer);
		pBlackboard->GetData("DetectionRadius", detectionRadius);
		assert(pAgent && "agent not found");
		assert(pPlayer && "player not found");
		assert(!isnan(detectionRadius) && "no detection radius");

		const bool isInDetectionRadius = Elite::DistanceSquared(
			pAgent->GetPosition(), pPlayer->GetPosition()) < detectionRadius * detectionRadius && pAgent->HasLineOfSight(pPlayer->GetPosition());
		//const bool isInLineOfSight
		//if(isInDetectionRadius)
		//{
		//	std::cout << "agent is detected!" << std::endl;
		//}
		//else
		//{
		//	std::cout << "agent is NOT detected!" << std::endl;
		//}
		return isInDetectionRadius;
	}

	bool NotHasArriveLastPos(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{ nullptr };
		Elite::Vector2 lastPos{};
		bool hasArrived{};

		bool gotAgent = pBlackboard->GetData("Agent", pAgent);
		bool gotLastPos = pBlackboard->GetData("LastSeenPos", lastPos);
		bool gotHasArrived = pBlackboard->GetData("HasArrived", hasArrived);

		assert(gotAgent && "Agent not found in blackboard");
		assert(gotLastPos && "LastSeenPos not found in blackboard");
		assert(gotHasArrived && "HasArrived not found in blackboard");

		//float distanceSq = Elite::DistanceSquared(pAgent->GetPosition(), lastPos);
		//bool closeEnough = distanceSq <= 4.0f;

		//std::cout << "Distance to LastSeenPos: " << sqrt(distanceSq) << std::endl;
		std::cout << "has arrived: " << hasArrived << std::endl;
		if (!hasArrived)
		{
			//if (closeEnough)
			//{
			//	std::cout << "Agent is close enough\n";
			//	//pBlackboard->ChangeData("HasArrived", true);
			//	return false;
			//}
			//else
			//{
			//	std::cout << "Agent is NOT close enough\n";
			//	//pBlackboard->ChangeData("HasArrived", false);
			//	return true;
			//}
			return true;
		}
		else return false;
		

	}

	bool NotSearchingForTooLong(Elite::Blackboard* pBlackboard)
	{
		using namespace std::chrono;

		steady_clock::time_point startTime{};
		float maxTime{};
		bool hasArrived{};
		Elite::Vector2 lastPos{};

		pBlackboard->GetData("LastSeenPos", lastPos);
		pBlackboard->GetData("SearchTimer", startTime);
		pBlackboard->GetData("MaxSearchTimer", maxTime);
		pBlackboard->GetData("HasArrived", hasArrived);

		auto now = steady_clock::now();
		float elapsed = duration_cast<duration<float>>(now - startTime).count();
		//std::cout << "Elapsed search time: " << elapsed << " seconds\n";
		if (elapsed >= maxTime)
		{
			pBlackboard->ChangeData("LastSeenPos", Elite::ZeroVector2);
			pBlackboard->ChangeData("HasArrived", false);
			return false;
		}
		else
			return true;
	}

	bool IsNearLastSeenPos(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{ nullptr };
		Elite::Vector2 lastPos{};
		bool hasArrived{};
		pBlackboard->GetData("Agent", pAgent);
		pBlackboard->GetData("LastSeenPos", lastPos);
		pBlackboard->GetData("HasArrived", hasArrived);

		
		assert(pAgent && "Agent not found in blackboard");
		assert(!isnan(lastPos.x) && !isnan(lastPos.y) && "LastSeenPos not valid");
		
		//std::cout << "last pos "<< lastPos.x<< lastPos.y << std::endl;
		float distanceSq = Elite::DistanceSquared(pAgent->GetPosition(), lastPos);
		bool closeEnough = distanceSq <= 2.0f;

		if (closeEnough)
		{
			std::cout << "agent IS near last pos" << std::endl;
			std::cout << "has arrived: " <<hasArrived << std::endl;
			return true;
		}
		else
		{
			std::cout << "agent IS NOT near last pos" << std::endl;
			return false;
		}
		
	}
}

#endif