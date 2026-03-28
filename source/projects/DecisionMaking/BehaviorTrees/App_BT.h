#pragma once
//-----------------------------------------------------------------
// Includes & Forward Declarations
//-----------------------------------------------------------------
#include "framework/EliteInterfaces/EIApp.h"
#include "projects/DecisionMaking/SmartAgent.h"
#include "projects/Movement/SteeringBehaviors/SteeringHelpers.h"
#include "framework/EliteAI/EliteGraphs/EliteGraphAlgorithms/EPathSmoothing.h"
#include "framework/EliteMath/EVector2.h"
#include "framework/EliteMath/EMath.h"

//Forward declarations
class NavigationColliderElement;
class SteeringAgent;
class PathFollow;

namespace Elite
{
	class NavGraph;
}

//-----------------------------------------------------------------
// Application
//-----------------------------------------------------------------
class App_BT final : public IApp
{
public:
	//Constructor & Destructor
	App_BT() = default;
	virtual ~App_BT();

	//App Functions
	void Start() override;
	void Update(float deltaTime) override;
	void Render(float deltaTime) const override;

private:
	Elite::Blackboard* CreateBlackboard(SmartAgent* const smartAgent);

	//Datamembers
	// --AI--
	// ...

	// --Agents--
	SteeringAgent* m_pPlayer = nullptr;
	SmartAgent* m_pGuard = nullptr;
	PathFollow* m_pPlayerPathFollow = nullptr;
	PathFollow* m_pGuardPathFollow = nullptr;
	Seek* m_pChaseSeek = nullptr;
	Wander* m_pWander = nullptr;
	TargetData m_Target{};
	Elite::Vector2 m_LastSeenPos{};
	bool m_HasArrived {};
	//bool m_LostThePlayer{};
	float m_AgentRadius = 1.0f;
	float m_PlayerSpeed = 16.0f;
	float m_GuardSpeed = 8.0f;
	float m_DetectionRadius = 10.0f;
	float m_MaxSearchTime = 5.0f;
	std::chrono::steady_clock::time_point m_StartSearchTime{};

	// --Level--
	std::vector<NavigationColliderElement*> m_vNavigationColliders = {};

	// --Pathfinder--
	std::vector<Elite::Vector2> m_vPath;
	std::vector<Elite::Vector2> m_PatrolPath;

	// --Graph--
	Elite::NavGraph* m_pNavGraph = nullptr;

	// --Debug drawing information--
	static bool sShowPolygon;
	static bool sDrawPlayerPath;
	static bool sDrawPatrolPath;
	static bool sDrawDetectionRadius;

	void UpdateImGui();

private:
	//C++ make the class non-copyable
	App_BT(const App_BT&) = delete;
	App_BT& operator=(const App_BT&) = delete;
};
