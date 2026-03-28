#include "stdafx.h"
#include "App_PathfindingThetaStar.h"
#include "framework/EliteAI/EliteGraphs/EliteGraphAlgorithms/EThetaStar.h"
#include "framework/EliteAI/EliteGraphs/EliteGraphAlgorithms/EHeuristic.h"
#include "projects/Movement/SteeringBehaviors/SteeringAgent.h"
#include "projects/Movement/SteeringBehaviors/PathFollow/PathFollowSteeringBehavior.h"

using namespace Elite;

App_PathfindingThetaStar::~App_PathfindingThetaStar()
{
	SAFE_DELETE(m_pTerrainGraph);
	SAFE_DELETE(m_pAgent);
	SAFE_DELETE(m_pPathFollowBehavior);
}

void App_PathfindingThetaStar::Start()
{
	float worldWidth = COLUMNS * m_SizeCell;
	float worldHeight = ROWS * m_SizeCell;

	Vector2 gridCenter(worldWidth / 2.f, worldHeight / 2.f);

	DEBUGRENDERER2D->GetActiveCamera()->SetZoom(70.0f);
	DEBUGRENDERER2D->GetActiveCamera()->SetCenter(gridCenter);

	MakeGridGraph();

	m_pPathFollowBehavior = new PathFollow();
	m_pAgent = new SteeringAgent(2.f);
	m_pAgent->SetSteeringBehavior(m_pPathFollowBehavior);
	m_pAgent->SetMass(0.1f);
	m_pAgent->SetMaxLinearSpeed(20.f);
	m_pAgent->SetMaxAngularSpeed(90.f);
	m_pAgent->SetAutoOrient(true);

	m_startPathId =67;
	m_endPathId = 98;
	CalculatePath();
}

void App_PathfindingThetaStar::Update(float deltaTime)
{
	UNREFERENCED_PARAMETER(deltaTime);

	if (INPUTMANAGER->IsMouseButtonUp(InputMouseButton::eMiddle))
	{
		const MouseData& mouseData = INPUTMANAGER->GetMouseData(InputType::eMouseButton, InputMouseButton::eMiddle);
		Vector2 mousePos = DEBUGRENDERER2D->GetActiveCamera()->ConvertScreenToWorld({ (float)mouseData.X, (float)mouseData.Y });

		int closestNode = m_pTerrainGraph->GetNodeIdAtPosition(mousePos);
		if (m_StartSelected)
		{
			m_startPathId = closestNode;
			CalculatePath();
		}
		else
		{
			m_endPathId = closestNode;
			CalculatePath();
		}
	}

	if (m_GraphEditor.UpdateGraph(m_pTerrainGraph))
	{
		CalculatePath();
	}

	UpdateImGui();
	m_pAgent->Update(deltaTime);
}

void App_PathfindingThetaStar::Render(float deltaTime) const
{
	UNREFERENCED_PARAMETER(deltaTime);

	m_GraphRenderer.RenderGraph(m_pTerrainGraph,
		m_bDrawGrid,
		m_bDrawNodeNumbers,
		m_bDrawConnections,
		m_bDrawConnectionsCosts);


	if (!m_vPath.empty())
		m_GraphRenderer.HighlightNodes(m_pTerrainGraph, m_vPath);

	if (m_startPathId != invalid_node_id)
		m_GraphRenderer.HighlightNodes(m_pTerrainGraph, { m_pTerrainGraph->GetNode(m_startPathId) }, START_NODE_COLOR);

	if (m_endPathId != invalid_node_id)
		m_GraphRenderer.HighlightNodes(m_pTerrainGraph, { m_pTerrainGraph->GetNode(m_endPathId) }, END_NODE_COLOR);

	m_pAgent->Render(deltaTime);
}

void App_PathfindingThetaStar::MakeGridGraph()
{
	m_pTerrainGraph = new TerrainGridGraph(COLUMNS, ROWS, m_SizeCell, false, true, static_cast<float>(m_SizeCell), m_SizeCell * 1.5f);
	
	m_pTerrainGraph->SetNodeTerrainType(108, TerrainType::Water);
	m_pTerrainGraph->SetNodeTerrainType(88, TerrainType::Water);
	m_pTerrainGraph->SetNodeTerrainType(68, TerrainType::Water);
	m_pTerrainGraph->SetNodeTerrainType(46, TerrainType::Water);
	m_pTerrainGraph->SetNodeTerrainType(47, TerrainType::Water);
	m_pTerrainGraph->SetNodeTerrainType(48, TerrainType::Water);
	

	
	m_pTerrainGraph->RemoveAllConnectionsWithNode(108);
	m_pTerrainGraph->RemoveAllConnectionsWithNode(88);
	m_pTerrainGraph->RemoveAllConnectionsWithNode(68);
	m_pTerrainGraph->RemoveAllConnectionsWithNode(46);
	m_pTerrainGraph->RemoveAllConnectionsWithNode(47);
	m_pTerrainGraph->RemoveAllConnectionsWithNode(48);
	
	
	
}

void App_PathfindingThetaStar::UpdateImGui()
{
#ifdef PLATFORM_WINDOWS
#pragma region UI
	// UI
	{
		// Setup
		const int menuWidth = 200;
		const int width = DEBUGRENDERER2D->GetActiveCamera()->GetWidth();
		const int height = DEBUGRENDERER2D->GetActiveCamera()->GetHeight();
		bool windowActive = true;
		ImGui::SetNextWindowPos(ImVec2((float)width - menuWidth - 10, 10));
		ImGui::SetNextWindowSize(ImVec2((float)menuWidth, (float)height - 20));
		ImGui::Begin("Gameplay Programming", &windowActive, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
		ImGui::PushAllowKeyboardFocus(false);

		// Controls
		ImGui::Text("CONTROLS");
		ImGui::Indent();
		ImGui::Text("LMB: target");
		ImGui::Text("RMB: start");
		ImGui::Text("MMB: select");
		ImGui::Unindent();

		/* Spacing */ ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing(); ImGui::Spacing();

		// Stats
		ImGui::Text("STATS");
		ImGui::Indent();
		ImGui::Text("%.3f ms/frame", 1000.0f / ImGui::GetIO().Framerate);
		ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);
		ImGui::Unindent();

		/* Spacing */ ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing(); ImGui::Spacing();

		// Theta* Section
		ImGui::Text("Theta* Pathfinding");
		ImGui::Spacing();

		std::string buttonText{ m_StartSelected ? "Start Node" : "End Node" };
		if (ImGui::Button(buttonText.c_str()))
		{
			m_StartSelected = !m_StartSelected;
		}

		ImGui::Checkbox("Grid", &m_bDrawGrid);
		ImGui::Checkbox("NodeNumbers", &m_bDrawNodeNumbers);
		ImGui::Checkbox("Connections", &m_bDrawConnections);
		ImGui::Checkbox("Connections Costs", &m_bDrawConnectionsCosts);

		if (ImGui::Combo("Heuristic", &m_SelectedHeuristic, "Manhattan\0Euclidean\0SqEuclidean\0Octile\0Chebyshev", 5))
		{
			switch (m_SelectedHeuristic)
			{
			case 0: m_heuristicFunction = HeuristicFunctions::Manhattan; break;
			case 1: m_heuristicFunction = HeuristicFunctions::Euclidean; break;
			case 2: m_heuristicFunction = HeuristicFunctions::SqEuclidean; break;
			case 3: m_heuristicFunction = HeuristicFunctions::Octile; break;
			default:
			case 4: m_heuristicFunction = HeuristicFunctions::Chebyshev; break;
			}
			CalculatePath();
		}

		
		if (ImGui::Button("Recalculate Path"))
		{
			CalculatePath();
		}

		// End UI
		ImGui::PopAllowKeyboardFocus();
		ImGui::End();
	}
#pragma endregion
#endif
}

void App_PathfindingThetaStar::CalculatePath()
{
	if (m_startPathId != invalid_node_id &&
		m_endPathId != invalid_node_id &&
		m_startPathId != m_endPathId)
	{
		ThetaStar pathfinder(m_pTerrainGraph, m_heuristicFunction);
		GraphNode* startNode = m_pTerrainGraph->GetNode(m_startPathId);
		GraphNode* endNode = m_pTerrainGraph->GetNode(m_endPathId);

		m_vPath = pathfinder.FindPath(startNode, endNode);
		std::cout << "New path calculated using Theta*" << std::endl;

		UpdateAgentPath(m_vPath);
	}
	else
	{
		m_vPath.clear();
	}
}

void App_PathfindingThetaStar::UpdateAgentPath(const std::vector<GraphNode*>& path)
{
	std::vector<Elite::Vector2> pathPositions;
	pathPositions.reserve(path.size());

	for (auto* node : path)
	{
		pathPositions.push_back(m_pTerrainGraph->GetNodePos(node->GetId()));
	}

	m_pPathFollowBehavior->SetPath(pathPositions);
	m_pAgent->SetPosition(m_pTerrainGraph->GetNodePos(m_startPathId));
	m_pAgent->SetAutoOrient(true);
}
