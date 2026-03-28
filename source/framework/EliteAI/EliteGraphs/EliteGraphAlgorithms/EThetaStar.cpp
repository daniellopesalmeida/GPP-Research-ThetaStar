#include "stdafx.h"
#include "EThetaStar.h"
#include <algorithm>
#include <framework/EliteAI/EliteGraphs/EliteTerrainGridGraph/ETerrainGraphNode.h>
#include <unordered_set>

namespace Elite
{

	ThetaStar::ThetaStar(Graph* pGraph, Heuristic heuristic)
		: m_pGraph(pGraph)
		, m_HeuristicFunction(heuristic)
	{
	}

	std::vector<GraphNode*> ThetaStar::FindPath(GraphNode* startNode, GraphNode* goalNode)
	{
		if (!startNode || !goalNode)
			return {};

		using NodeCostPair = std::pair<float, GraphNode*>;

		struct CompareCost
		{
			bool operator()(const NodeCostPair& a, const NodeCostPair& b) const
			{
				return a.first > b.first;
			}
		};

		std::priority_queue<NodeCostPair, std::vector<NodeCostPair>, CompareCost> openList;
		std::unordered_set<GraphNode*> closedList;
		std::unordered_map<GraphNode*, GraphNode*> cameFrom;
		std::unordered_map<GraphNode*, float> gCosts;
		std::unordered_map<GraphNode*, float> fCosts;

		auto dist = [this](GraphNode* a, GraphNode* b) { return Distance(a, b); };
		auto heuristic = [this](GraphNode* a, GraphNode* b) { return HeuristicCost(a, b); };

		// Initialize
		gCosts[startNode] = 0.f;
		fCosts[startNode] = heuristic(startNode, goalNode);
		cameFrom[startNode] = startNode;
		openList.push({ fCosts[startNode], startNode });

		while (!openList.empty())
		{
			GraphNode* current = openList.top().second;
			openList.pop();

			if (closedList.find(current) != closedList.end())
				continue;
			closedList.insert(current);

			if (current == goalNode)
				break;

			for (GraphConnection* conn : m_pGraph->GetConnectionsFromNode(current->GetId()))
			{
				GraphNode* neighbor = m_pGraph->GetNode(conn->GetToNodeId());
				if (closedList.find(neighbor) != closedList.end())
					continue;

				GraphNode* parent = cameFrom[current];

				float tentativeG;
				if (HasLineOfSight(parent, neighbor))
				{
					tentativeG = gCosts[parent] + GetConnectionCost(parent, neighbor);
					if (gCosts.find(neighbor) == gCosts.end() || tentativeG < gCosts[neighbor])
					{
						cameFrom[neighbor] = parent;
						gCosts[neighbor] = tentativeG;
						fCosts[neighbor] = tentativeG + heuristic(neighbor, goalNode);
						openList.push({ fCosts[neighbor], neighbor });
					}
				}
				else
				{
					tentativeG = gCosts[current] + conn->GetCost();
					if (gCosts.find(neighbor) == gCosts.end() || tentativeG < gCosts[neighbor])
					{
						cameFrom[neighbor] = current;
						gCosts[neighbor] = tentativeG;
						fCosts[neighbor] = tentativeG + heuristic(neighbor, goalNode);
						openList.push({ fCosts[neighbor], neighbor });
					}
				}
			}
		}

		// Reconstruct path
		std::vector<GraphNode*> path;
		if (cameFrom.find(goalNode) == cameFrom.end())
			return path;

		GraphNode* current = goalNode;
		while (current != startNode)
		{
			path.push_back(current);
			current = cameFrom[current];
			if (!current) break;
		}
		path.push_back(startNode);
		std::reverse(path.begin(), path.end());

		return path;
	}

	bool ThetaStar::HasLineOfSight(GraphNode* from, GraphNode* to) const
	{
		//Bresenham's line algorithm adapted for grid LOS
		//https://en.wikipedia.org/wiki/Theta*

		Elite::Vector2 startPos = m_pGraph->GetNodePos(from->GetId());
		Elite::Vector2 endPos = m_pGraph->GetNodePos(to->GetId());

		int x0 = static_cast<int>(startPos.x);
		int y0 = static_cast<int>(startPos.y);
		int x1 = static_cast<int>(endPos.x);
		int y1 = static_cast<int>(endPos.y);

		int dx = abs(x1 - x0);
		int dy = abs(y1 - y0);

		int sx = (x0 < x1) ? 1 : -1;
		int sy = (y0 < y1) ? 1 : -1;

		int err = dx - dy;

		while (true)
		{
			int nodeId = m_pGraph->GetNodeIdAtPosition(Elite::Vector2(float(x0), float(y0)));
			if (nodeId == invalid_node_id)
				return false;

			GraphNode* baseNode = m_pGraph->GetNode(nodeId);
			if (!baseNode)
				return false;

			TerrainGraphNode* terrainNode = static_cast<TerrainGraphNode*>(baseNode);
			if (terrainNode->GetTerrainType() == TerrainType::Water)
				return false;

			if (x0 == x1 && y0 == y1)
				break;

			int e2 = 2 * err;
			if (e2 > -dy)
			{
				err -= dy;
				x0 += sx;
			}
			if (e2 < dx)
			{
				err += dx;
				y0 += sy;
			}
		}
		return true;
	}

	float ThetaStar::Distance(GraphNode* a, GraphNode* b) const
	{
		Elite::Vector2 diff = b->GetPosition() - a->GetPosition();
		return diff.Magnitude();
	}

	float ThetaStar::HeuristicCost(GraphNode* pStartNode, GraphNode* pEndNode) const
	{
		Vector2 toDestination = m_pGraph->GetNodePos(pEndNode->GetId()) - m_pGraph->GetNodePos(pStartNode->GetId());
		return m_HeuristicFunction(abs(toDestination.x), abs(toDestination.y));
	}

	float ThetaStar::GetConnectionCost(GraphNode* from, GraphNode* to) const
	{
		for (GraphConnection* conn : m_pGraph->GetConnectionsFromNode(from->GetId()))
		{
			if (conn->GetToNodeId() == to->GetId())
				return conn->GetCost();
		}
		return Distance(from, to);
	}

	
}