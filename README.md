# Theta* Pathfinding

## Introduction

Pathfinding on a map is a fundamental problem in many computer games.
Typically a grid is superimposed over the map where each cell in the grid forms a uniquestate.
A state-space-based search algorithm, such as A*, is then used for finding the optimal(shortest) path.

**Theta\*** is an extension of the classic A* pathfinding algorithm that allows for **any-angle movement**, rather than restricting movement to the edges of a grid. This results in shorter and more natural-looking paths, especially in open environments.

Unlike A*, which always chooses a parent from immediate neighbors, Theta* uses **line-of-sight checks** to allow any visible node to become a parent, enabling direct shortcuts across the grid when possible.

![Smooth path illustration](https://theory.stanford.edu/~amitp/GameProgramming/splines.png?2022-01-14-09-20-48)
*Source: Amit Patel, theory.stanford.edu (Goals & Pathfinding)*

![Smooth path illustration](https://cdn.hashnode.com/res/hashnode/image/upload/v1649647823824/VbiYMMt3y.png?auto=compress,format&format=webp)
*Source: Theta*: A Simple Any-Angle Algorithm based on A**


---

## Implementation

The algorithm is implemented in the `ThetaStar` class and follows these main components:

### Key Components

- **Graph Representation**: Uses a grid-based graph (`Graph`) and `GraphNode`s, where each node knows its position and neighbors.
- **Line-of-Sight Checking**: Uses an adapted **Bresenham’s Line Algorithm** to determine if a direct, unobstructed path exists between two nodes, avoiding terrain like water.
- **Heuristic**: Supports heuristics such as Euclidean or Manhattan distances, with **Euclidean distance** typically used for smooth navigation.
- **Cost Calculation**: If a node’s parent has direct line-of-sight to a neighbor, it calculates the cost from the parent directly; otherwise, it defaults to standard A* neighbor traversal.

### Core Logic

- Initializes a priority queue (`open list`) sorted by `f-cost = g-cost + h-cost(heuristic)`.
- Uses a `cameFrom` map to track each node's optimal parent for path reconstruction.
```cpp
gCosts[startNode] = 0.f;
fCosts[startNode] = heuristic(startNode, goalNode);
cameFrom[startNode] = startNode;
openList.push({ fCosts[startNode], startNode });
```
- For each node popped from the open list:
  - Iterates over its neighbors.
```cpp
while (!openList.empty())
		{
			for (GraphConnection* conn : m_pGraph->GetConnectionsFromNode(current->GetId()))
			{
				//iterates over neighours

				if (HasLineOfSight(parent, neighbor))
				{
					//checks line of sight
				}
				else
				{
					//falls back to A*
				}
			}

			//tracks back using closed list
		}
```
  - If there is **line of sight** from the node’s parent to the neighbor (main diference from A*):
    - Attempts to update the neighbor's `g-cost` and parent using that direct path (Theta* shortcut).
```cpp
bool ThetaStar::HasLineOfSight(GraphNode* from, GraphNode* to) const
```
  - Otherwise:
    - Falls back to the standard A* update from the current node.
- Maintains:
  - `gCosts` — the shortest known distance from the start node.
  - `fCosts` — the estimated total cost (`g + heuristic`).
  - `closedSet` to avoid reprocessing nodes.
- After reaching the goal node, reconstructs the path by walking backward through the `cameFrom` map.

### Example
![Example](images/example2.png)
![Example](images/example1.gif)

## Conclusion

Theta* is ideal for AI navigation in games and simulations where smooth, realistic movement is desired. It has a balance between pathfinding and runtime performance by combining A*'s informed search with visibility checks.

In open areas, it outperforms A* in path length and realism, with minimal additional computational cost when implemented efficiently.

In cases where the map has many obstacles the increased computational cost of Line of Sight, A* is faster.

## References

- Nash, A., & Koenig, S. (2015). *Theta** for Any-Angle Pathfinding.  
  [Game AI Pro 2 – Chapter 16](https://www.gameaipro.com/GameAIPro2/GameAIPro2_Chapter16_Theta_Star_for_Any-Angle_Pathfinding.pdf)

- [Amit Patel’s A* Tutorial](https://theory.stanford.edu/~amitp/GameProgramming/)

- [RedBlobGames – Pathfinding Visualized](https://www.redblobgames.com/pathfinding/)

- [Theta* Pathfinding Overview – movel.ai](https://news.movel.ai/theta-star?x-host=news.movel.ai)


