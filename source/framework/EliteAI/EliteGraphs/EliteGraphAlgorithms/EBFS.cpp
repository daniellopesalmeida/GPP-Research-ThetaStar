#include "stdafx.h"
#include "EBFS.h"

#include "../EliteGraph/EGraph.h"
#include "../EliteGraph/EGraphNode.h"
#include "../EliteGraph/EGraphConnection.h"

using namespace Elite;

BFS::BFS(Graph* const pGraph)
	: m_pGraph(pGraph)
{
}

//Breath First Search Algorithm searches for a path from the startNode to the destinationNode
std::vector<GraphNode*> BFS::FindPath(GraphNode* const pStartNode, GraphNode* const pDestinationNode)
{
	if (!pStartNode || !pDestinationNode)
		return {}; // Return empty vector if input nodes are invalid

	if (pStartNode == pDestinationNode)
		return { pStartNode }; // Return path containing only the start node
	//container
	std::queue<GraphNode*> openList{};
	std::map<GraphNode*, GraphNode*> closedList{};

	//kickstart
	openList.push(pStartNode);
	bool pathFound = false;

	//while we still have nodes to process, and we didnt early out, we are going to check nodes
	while (!openList.empty())
	{
		GraphNode* const pCurrentNode = openList.front();

		openList.pop();

		//early out if we reached destination
		if (pCurrentNode == pDestinationNode)
		{
			pathFound = true;
			break;
		}

		//loop over all the connection of the current node
		for (GraphConnection* const pConnection : m_pGraph->GetConnectionsFromNode(pCurrentNode->GetId()))
		{
			//get node of the connection
			GraphNode* const pNextNode = m_pGraph->GetNode(pConnection->GetToNodeId());

			//check if this node is already closed list - no double checking
			if (closedList.find(pNextNode) == closedList.end())
			{
				openList.push(pNextNode);
				closedList[pNextNode] = pCurrentNode;
			}
		}
	}

	if (!pathFound)
		return {};

	//backtrack to get final path
	std::vector<GraphNode*> path{};
	GraphNode* pCurrentNode=pDestinationNode;

	while (pCurrentNode != pStartNode)
	{
		path.push_back(pCurrentNode);
		pCurrentNode = closedList.at(pCurrentNode);
	}
	path.push_back(pStartNode);
	std::reverse(path.begin(), path.end());
	 

	return path;
}