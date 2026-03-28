#pragma once
#include <stack>
#include "../EliteGraph/EGraph.h"
#include "../EliteGraph/EGraphConnection.h"
#include "../EliteGraph/EGraphNode.h"

namespace Elite
{
	enum class Eulerianity
	{
		notEulerian,
		semiEulerian,
		eulerian,
	};

	class EulerianPath final
	{
	public:
		EulerianPath(Graph* const pGraph);

		Eulerianity IsEulerian() const;
		std::vector<GraphNode*> FindPath(Eulerianity& eulerianity) const;

	private:
		void VisitAllNodesDFS(const std::vector<GraphNode*>& pNodes, std::vector<bool>& visited, int startIndex) const;
		bool IsConnected() const;

		Graph* m_pGraph;
	};

	inline EulerianPath::EulerianPath(Graph* const pGraph)
		: m_pGraph(pGraph)
	{
	}

	inline Eulerianity EulerianPath::IsEulerian() const
	{
		// If the graph is not connected, there can be no Eulerian Trail
		if (IsConnected())
			return Eulerianity::notEulerian;

		// Count nodes with odd degree 
		auto& nodes = m_pGraph->GetAllNodes();
		int oddCount = 0;
		for (const auto& node : nodes)
		{
			auto& connection = m_pGraph->GetConnectionsFromNode(node->GetId());
			if (connection.size() & 1)
				++oddCount;

		}

		// A connected graph with more than 2 nodes with an odd degree (an odd amount of connections) is not Eulerian
		if (oddCount > 2)
			return Eulerianity::notEulerian;

		// A connected graph with exactly 2 nodes with an odd degree is Semi-Eulerian
		// An Euler trail can be made, but only starting and ending in these 2 nodes
		else if (oddCount == 2 && nodes.size() != 2)
			return Eulerianity::semiEulerian;

		// A connected graph with no odd nodes is Eulerian
		return Eulerianity::eulerian;
	}

	inline std::vector<GraphNode*> EulerianPath::FindPath(Eulerianity& eulerianity) const
	{
		// Get a copy of the graph because this algorithm involves removing edges
		auto graphCopy = m_pGraph->Clone();
		auto path = std::vector<GraphNode*>();
		int nrOfNodes = graphCopy->GetAmountOfNodes();

		// Check if there can be an Euler path
		// If this graph is not eulerian, return the empty path
		
		// Find a valid starting id for the algorithm

		// Start algorithm loop
		//std::stack<int> nodeStack;
		//eulerianity = IsEulerian();
		//if (eulerianity == Eulerianity::notEulerian)
		//	return path;
		//
		//std::stack<int> nodeStack;
		//auto currentNode = m_pGraph->GetAllNodes()[0];
		//
		//auto nodes = m_pGraph->GetAllNodes();
		//int nodeIndex = 0;
		//for (auto* n : nodes)
		//{
		//	auto connections = graphCopy->GetConnectionsFromNode(n);
		//	if (connections.size() & 1)
		//	{
		//		currentNode = n;
		//		nodeStack.push(nodeIndex);
		//		break;
		//	}
		//	nodeIndex++;
		//}
		//if (nodeStack.size() == 0)
		//	nodeStack.push(0);
		//
		//// Start algorithm loop
		//do
		//{
		//	const auto nodeConnections = graphCopy->GetConnectionsFromNode(currentNode);
		//	if (nodeConnections.size() > 0)
		//	{
		//		nodeStack.push(currentNode->GetId());
		//		currentNode = m_pGraph->GetNode(nodeConnections.front()->GetToNodeId());
		//		graphCopy->RemoveConnection(nodeConnections.front()->GetFromNodeId(), currentNode->GetId());
		//	}
		//	else
		//	{
		//		path.emplace_back(currentNode);
		//		if (nodeStack.size() > 0)
		//			currentNode = m_pGraph->GetNode(nodeStack.top());
		//		nodeStack.pop();
		//	}
		//
		//	if (currentNode->GetId() == -1)
		//	{
		//		std::reverse(path.begin(), path.end());
		//		return path;
		//	}
		//} while (!(nodeStack.size() == 0 && graphCopy->GetConnectionsFromNode(currentNode).size() == 0));
		eulerianity = IsEulerian();
		int currentNodeIndex = 0;

		auto nodes = m_pGraph->GetAllNodes();

		if (eulerianity == Eulerianity::eulerian)
		{
			for (auto n : nodes)
			{
				currentNodeIndex = n->GetId();
			}
		}
		else if (eulerianity == Eulerianity::semiEulerian)
		{
			for (auto n : nodes)
			{
				auto connections = m_pGraph->GetConnectionsFromNode(n);

				if (connections.size() & 1)
				{
					currentNodeIndex = n->GetId();
					break;
				}
			}
		}
		else
		{
			return path;
		}

		// Start algorithm loop
		std::stack<int> nodeStack;

		while ((graphCopy->GetConnectionsFromNode(currentNodeIndex).size() != 0) || (nodeStack.size() != 0))
		{
			auto connections = graphCopy->GetConnectionsFromNode(currentNodeIndex);
			if (connections.size() != 0)
			{
				nodeStack.push(currentNodeIndex);

				currentNodeIndex = connections.back()->GetToNodeId();
				graphCopy->RemoveConnection(nodeStack.top(), currentNodeIndex);
			}
			else
			{
				path.push_back(m_pGraph->GetNode(currentNodeIndex));
				currentNodeIndex = nodeStack.top();
				nodeStack.pop();
			}
		}

		path.push_back(m_pGraph->GetNode(currentNodeIndex));

		std::reverse(path.begin(), path.end()); // reverses order of the path
		return path;
	}

	inline void EulerianPath::VisitAllNodesDFS(const std::vector<GraphNode*>& pNodes, std::vector<bool>& visited, int startIndex ) const
	{
		// mark the visited node
		visited[startIndex] = true;
		
		// Ask the graph for the connections from that node
		auto& connections = m_pGraph->GetConnectionsFromNode(pNodes[startIndex]->GetId());
		
		// recursively visit any connected nodes that were not visited before
		for (const auto& connection : connections)
		{
			int nextNodeIndex = connection->GetToNodeId();
			for (auto idx = 0; idx < pNodes.size(); ++idx)
			{
				if (pNodes[idx]->GetId() == nextNodeIndex && !visited[idx])
				{
					VisitAllNodesDFS(pNodes, visited, idx);
				}
			}
		}
		// Tip: use an index-based for-loop to find the correct index
	}

	inline bool EulerianPath::IsConnected() const
	{
		auto nodes = m_pGraph->GetAllNodes();
		if (nodes.size() == 0)
			return false;

		
		// pick a starting node index
		int startIdx = 0;
		std::vector<bool> visited(nodes.size(), false);

		// start a depth-first-search traversal from that index
		VisitAllNodesDFS(nodes, visited, startIdx);

		// If any node was never visited, this graph is not connected
		for (bool nodeVisited : visited)
		{
			if (!nodeVisited)
				return false;
		}

		return true;
		
	}
}