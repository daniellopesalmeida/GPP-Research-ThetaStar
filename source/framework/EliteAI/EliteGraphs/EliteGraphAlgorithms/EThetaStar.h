
#pragma once
#include <vector>
#include <queue>
#include <unordered_map>
#include "../EliteGraph/EGraph.h"
#include "../EliteGraph/EGraphConnection.h"
#include "../EliteGraph/EGraphNode.h"
#include "EHeuristic.h"

namespace Elite
{
	class ThetaStar
	{
	public:
		ThetaStar(Graph* pGraph, Heuristic heuristic);

		std::vector<GraphNode*> FindPath(GraphNode* startNode, GraphNode* goalNode);

	private:
		bool HasLineOfSight(GraphNode* from, GraphNode* to) const;
		float Distance(GraphNode* a, GraphNode* b) const;
		float HeuristicCost(GraphNode* pStartNode, GraphNode* pEndNode) const;
		float GetConnectionCost(GraphNode* from, GraphNode* to) const;
		

		Graph* m_pGraph;
		Heuristic m_HeuristicFunction;
	};
}