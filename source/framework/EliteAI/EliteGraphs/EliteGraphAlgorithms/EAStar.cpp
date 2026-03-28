#include "stdafx.h"
#include "EAStar.h"

using namespace Elite;

AStar::AStar(Graph* const pGraph, Heuristic hFunction)
	: m_pGraph(pGraph)
	, m_HeuristicFunction(hFunction)
{
}

std::vector<GraphNode*>AStar::FindPath(GraphNode* const pStartNode, GraphNode* const pGoalNode)
{
	
	if (!pStartNode || !pGoalNode)
		return {}; // Invalid input
	
	using NodeCostPair = std::pair<float, GraphNode*>;
	
	struct CompareCost
	{
		bool operator()(const NodeCostPair& a, const NodeCostPair& b) const
		{
			return a.first > b.first;
		}
	};
	
	std::priority_queue<NodeCostPair, std::vector<NodeCostPair>, CompareCost> openList;
	std::unordered_map<GraphNode*, GraphNode*> cameFrom;
	std::unordered_map<GraphNode*, float> gCosts;
	std::unordered_map<GraphNode*, float> fCosts;
	
	gCosts[pStartNode] = 0;
	fCosts[pStartNode] = GetHeuristicCost(pStartNode, pGoalNode);
	openList.push({ fCosts[pStartNode], pStartNode });
	
	while (!openList.empty())
	{
		GraphNode* pCurrentNode = openList.top().second;
		openList.pop();
	
		if (pCurrentNode == pGoalNode)
			break; // Goal found
	
		for (GraphConnection* const pConnection : m_pGraph->GetConnectionsFromNode(pCurrentNode->GetId()))
		{
			GraphNode* pNextNode = m_pGraph->GetNode(pConnection->GetToNodeId());
			float newGCost = gCosts[pCurrentNode] + pConnection->GetCost();
	
			// If new path is better or node hasn't been visited
			if (gCosts.find(pNextNode) == gCosts.end() || newGCost < gCosts[pNextNode])
			{
				cameFrom[pNextNode] = pCurrentNode;
				gCosts[pNextNode] = newGCost;
				fCosts[pNextNode] = newGCost + GetHeuristicCost(pNextNode, pGoalNode);
				openList.push({ fCosts[pNextNode], pNextNode });
			}
		}
	}
	
	// Backtrack to construct path
	std::vector<GraphNode*> path;
	GraphNode* pCurrentNode = pGoalNode;
	
	if (cameFrom.find(pGoalNode) != cameFrom.end() || pStartNode == pGoalNode)
	{
		while (pCurrentNode)
		{
			path.push_back(pCurrentNode);
			pCurrentNode = cameFrom[pCurrentNode];
		}
		std::reverse(path.begin(), path.end());
	}


	return path;
}

float AStar::GetHeuristicCost(GraphNode* const pStartNode, GraphNode* const pEndNode) const
{
	Vector2 toDestination = m_pGraph->GetNodePos(pEndNode->GetId()) - m_pGraph->GetNodePos(pStartNode->GetId());
	return m_HeuristicFunction(abs(toDestination.x), abs(toDestination.y));
}