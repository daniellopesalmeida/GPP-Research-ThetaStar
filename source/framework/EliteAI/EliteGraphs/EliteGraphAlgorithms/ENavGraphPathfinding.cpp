#include "stdafx.h"

#include "ENavGraphPathfinding.h"
#include "framework/EliteAI/EliteGraphs/EliteGraphAlgorithms/EAStar.h"
#include "framework/EliteAI/EliteGraphs/EliteNavGraph/ENavGraph.h"

using namespace Elite;

std::vector<Vector2> NavMeshPathfinding::FindPath(const Vector2& startPos, const Vector2& endPos, 
	NavGraph* const pNavGraph, std::vector<Vector2>& debugNodePositions, std::vector<Portal>& debugPortals)
{
	//Create the path to return
	std::vector<Vector2> finalPath{};

	debugNodePositions.clear();

	//Get the startTriangle and endTriangle
	auto startTriangle = pNavGraph->GetNavMeshPolygon()->GetTriangleFromPosition(startPos);
	auto endTriangle = pNavGraph->GetNavMeshPolygon()->GetTriangleFromPosition(endPos);

	//If we don't have a valid startTriangle or endTriangle -> return empty path
	//If the startTriangle and endTriangle are the same -> return straight line path
	if (startTriangle == nullptr || endTriangle == nullptr)
	{
		return finalPath;
	}
	if (startTriangle == endTriangle)
	{
		finalPath.push_back(startPos);
		finalPath.push_back(endPos);
		return finalPath;
	}
	
	//=> Start looking for a path
	//Clone the graph (returns shared_ptr!)
	auto navGraphClone = pNavGraph->Clone();
	//NavGraph* navGraphClone = clone.get();
	

	//Create extra node for the Start Node (Agent's position) and add it to the graph. 
	NavGraphNode* pStartGraphNode = new NavGraphNode(-1, startPos);
	navGraphClone->AddNode(pStartGraphNode);

	//Make connections between the Start Node and the startTriangle nodes.
	for (auto idx : startTriangle->metaData.IndexLines)
	{
		const int nodeIdx = pNavGraph->GetNodeIdFromLineIndex(idx);
		if (nodeIdx != invalid_node_id)
		{
			float distance = Distance(pStartGraphNode->GetPosition(), navGraphClone->GetNodePos(nodeIdx));
			auto pConnection = new GraphConnection(pStartGraphNode->GetId(), nodeIdx, distance);
			navGraphClone->AddConnection(pConnection);
			//pConnection->SetCost(distance);
		}
	}

	//Create extra node for the End Node (endpos) and add it to the graph. 
	NavGraphNode* pEndGraphNode = new NavGraphNode(-1, endPos);
	navGraphClone->AddNode(pEndGraphNode);

	//Make connections between the End Node and the endTriangle nodes.
	for (auto idx : endTriangle->metaData.IndexLines)
	{
		const int nodeIdx = pNavGraph->GetNodeIdFromLineIndex(idx);
		if (nodeIdx != invalid_node_id)
		{
			float distance = Distance(pEndGraphNode->GetPosition(), navGraphClone->GetNodePos(nodeIdx));
			auto pConnection = new GraphConnection(pEndGraphNode->GetId(), nodeIdx, distance);
			navGraphClone->AddConnection(pConnection);
			//pConnection->SetCost(distance);
		}
	}


	//Run AStar on the new graph
	auto aStarPathFinder = new AStar(navGraphClone.get(), Elite::HeuristicFunctions::Euclidean);

	std::vector<GraphNode*> nodes{};
	nodes = aStarPathFinder->FindPath(pStartGraphNode, pEndGraphNode);

	for (auto node : nodes)
	{
		finalPath.push_back(node->GetPosition());
		debugNodePositions.push_back(node->GetPosition());
	}

	//Run optimiser on new graph, MAKE SURE the AStar path is working properly before starting the following section:
	debugPortals = SSFA::FindPortals(nodes, pNavGraph->GetNavMeshPolygon());
	finalPath = SSFA::OptimizePortals(debugPortals);

	delete aStarPathFinder;
	return finalPath;
}

std::vector<Vector2> Elite::NavMeshPathfinding::FindPath(const Vector2& startPos, const Vector2& endPos, NavGraph* const pNavGraph)
{
	std::vector<Vector2> debugNodePositions{};
	std::vector<Portal> debugPortals{};

	return FindPath(startPos, endPos, pNavGraph, debugNodePositions, debugPortals);
}