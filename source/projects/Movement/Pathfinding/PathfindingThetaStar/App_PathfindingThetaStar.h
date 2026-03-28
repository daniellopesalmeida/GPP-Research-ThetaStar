#pragma once
#include "framework/EliteInterfaces/EIApp.h"
#include "framework/EliteAI/EliteGraphs/EliteTerrainGridGraph/ETerrainGridGraph.h"
#include "framework/EliteAI/EliteGraphs/EliteGraphUtilities/EGraphEditor.h"
#include "framework/EliteAI/EliteGraphs/EliteGraphUtilities/EGraphRenderer.h"
#include "framework/EliteAI/EliteGraphs/EliteGraphAlgorithms/EHeuristic.h"
//#include "framework/EliteAI/EliteGraphs/EliteGraphAlgorithms/EThetaStar.h"

class SteeringAgent;
class PathFollow;

class App_PathfindingThetaStar final : public IApp
{
public:
	App_PathfindingThetaStar() = default;
	virtual ~App_PathfindingThetaStar();

	void Start() override;
	void Update(float deltaTime) override;
	void Render(float deltaTime) const override;

private:
	const bool ALLOW_DIAGONAL_MOVEMENT = true;
	Elite::Vector2 m_StartPosition = Elite::ZeroVector2;
	Elite::Vector2 m_TargetPosition = Elite::ZeroVector2;

	static const int COLUMNS = 20;
	static const int ROWS = 10;
	unsigned int m_SizeCell = 10;
	Elite::TerrainGridGraph* m_pTerrainGraph;

	int m_startPathId = invalid_node_id;
	int m_endPathId = invalid_node_id;
	std::vector<Elite::GraphNode*> m_vPath;

	Elite::GraphEditor m_GraphEditor{};
	Elite::GraphRenderer m_GraphRenderer{};

	bool m_bDrawGrid = true;
	bool m_bDrawNodeNumbers = false;
	bool m_bDrawConnections = false;
	bool m_bDrawConnectionsCosts = false;
	bool m_StartSelected = true;
	int m_SelectedHeuristic = 4;
	Elite::Heuristic m_heuristicFunction = Elite::HeuristicFunctions::Chebyshev;

	SteeringAgent* m_pAgent = nullptr;
	PathFollow* m_pPathFollowBehavior = nullptr;

	void MakeGridGraph();
	void UpdateImGui();
	void CalculatePath();
	void UpdateAgentPath(const std::vector<Elite::GraphNode*>& path);

	App_PathfindingThetaStar(const App_PathfindingThetaStar&) = delete;
	App_PathfindingThetaStar& operator=(const App_PathfindingThetaStar&) = delete;
};