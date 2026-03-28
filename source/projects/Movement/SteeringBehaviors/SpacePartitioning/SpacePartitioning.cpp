#include "stdafx.h"
#include "SpacePartitioning.h"
#include "projects\Movement\SteeringBehaviors\SteeringAgent.h"

// --- Cell ---
// ------------
Cell::Cell(float left, float bottom, float width, float height)
{
	boundingBox.bottomLeft = { left, bottom };
	boundingBox.width = width;
	boundingBox.height = height;
}

std::vector<Elite::Vector2> Cell::GetRectPoints() const
{
	auto left = boundingBox.bottomLeft.x;
	auto bottom = boundingBox.bottomLeft.y;
	auto width = boundingBox.width;
	auto height = boundingBox.height;

	std::vector<Elite::Vector2> rectPoints =
	{
		{ left , bottom  },
		{ left , bottom + height  },
		{ left + width , bottom + height },
		{ left + width , bottom  },
	};

	return rectPoints;
}

// --- Partitioned Space ---
// -------------------------
CellSpace::CellSpace(float width, float height, int rows, int cols, int maxEntities)
	: m_SpaceWidth(width)
	, m_SpaceHeight(height)
	, m_NrOfRows(rows)
	, m_NrOfCols(cols)
	, m_Neighbors(maxEntities)
	, m_NrOfNeighbors(0)
{
	//Calculate bounds of a cell
	m_CellWidth = width / cols;
	m_CellHeight = height / rows;

	//TODO: create the cells
	for (int posY{}; posY < m_NrOfRows; ++posY)
	{
		for (int posX{}; posX < m_NrOfCols; ++posX)
		{
			m_Cells.emplace_back(Cell(m_CellWidth * posX, m_CellHeight * posY, m_CellWidth, m_CellHeight));
		}
	}
}

void CellSpace::AddAgent(SteeringAgent* const agent)
{
	//Add the agent to the correct cell
	const int cellIdx = PositionToIndex(agent->GetPosition());
	m_Cells[cellIdx].agents.push_back(agent);
}

void CellSpace::AgentPositionChanged(SteeringAgent* const agent, const Elite::Vector2& oldPos)
{
	// TODO: Check if the agent needs to be moved to another cell.
	// Use the calculated index for oldPos and currentPos for this

	int oldIndex = PositionToIndex(oldPos);
	int newIndex = PositionToIndex(agent->GetPosition());

	if (oldIndex == newIndex) return;

	m_Cells[oldIndex].agents.remove(agent);
	m_Cells[newIndex].agents.push_back(agent);

	//if (oldIndex != newIndex)
	//{
	//	m_Cells[oldIndex].agents.remove(agent);
	//
	//	m_Cells[newIndex].agents.push_back(agent);
	//}

}

void CellSpace::RegisterNeighbors(SteeringAgent* const pAgent, float neighborhoodRadius)
{
	//TODO: Register the neighbors for the provided agent
	//Only check the cells that are within the radius of the neighborhood

	m_NrOfNeighbors = 0;
	

	Elite::Vector2 agentPos = pAgent->GetPosition();
	const Elite::Rect radiusRect(
		(agentPos - Elite::Vector2(neighborhoodRadius, neighborhoodRadius)),
		2.0f * neighborhoodRadius,
		2.0f * neighborhoodRadius);

	for (const Cell& cell : m_Cells)
	{
		if (IsOverlapping(radiusRect, cell.boundingBox))
		{
			
			for (SteeringAgent* neighbor : cell.agents)
			{
				if (neighbor == pAgent) continue;

				if (DistanceSquared(agentPos, neighbor->GetPosition()) < Elite::Square(neighborhoodRadius))
				{
					m_Neighbors[m_NrOfNeighbors] = neighbor;
					++m_NrOfNeighbors;
				}
			}
		}
	}
}

void CellSpace::EmptyCells()
{
	for (Cell& cell : m_Cells)
	{
		cell.agents.clear();
	}
}

void CellSpace::RenderCells(const Elite::Rect& highlightRect,bool debug) const
{
	//TODO: Render the cells with the number of agents inside of it
	//TIP: use DEBUGRENDERER2D->DrawPolygon(...) and Cell::GetRectPoints())
	//TIP: use DEBUGRENDERER2D->DrawString(...) 

	const Elite::Color outlineColor{ 1.0f, 0.0f, 0.0f,0.5f };  // Red outline
	const Elite::Color fillColor{ 1.0f, 1.0f, 0.0f, 0.5f }; // Yellow fill (semi-transparent)

	for (const Cell& cell : m_Cells)
	{
		const std::vector<Elite::Vector2> rectPoints = cell.GetRectPoints();

		if (debug && IsOverlapping(cell.boundingBox, highlightRect))
		{
			DEBUGRENDERER2D->DrawSolidPolygon(rectPoints.data(), rectPoints.size(), fillColor, 0.5f);
			
		}

		DEBUGRENDERER2D->DrawPolygon(rectPoints.data(), rectPoints.size(), outlineColor, 0.5f);

		DEBUGRENDERER2D->DrawString(Elite::Vector2{
			cell.boundingBox.bottomLeft.x + cell.boundingBox.width / 2.0f,
			cell.boundingBox.bottomLeft.y + cell.boundingBox.height / 2.0f },
			std::to_string(cell.agents.size()).c_str());
	}


}

int CellSpace::PositionToIndex(const Elite::Vector2& pos) const
{
	//TODO: Calculate the index of the cell based on the position
	int posX = static_cast<int>(pos.x / m_CellWidth);
	int posY = static_cast<int>(pos.y / m_CellHeight);

	posX = std::max(0, std::min(posX, m_NrOfCols - 1));
	posY = std::max(0, std::min(posY, m_NrOfRows - 1));

	return posY * m_NrOfCols + posX;
}