#include "stdafx.h"
#include "Flock.h"

#include "../SteeringAgent.h"
#include "../Steering/SteeringBehaviors.h"
#include "../CombinedSteering/CombinedSteeringBehaviors.h"

using namespace Elite;
Flock::Flock(
	int flockSize /*= 50*/, 
	float worldSize /*= 100.f*/, 
	SteeringAgent* const pAgentToEvade /*= nullptr*/, 
	bool trimWorld /*= false*/)

	: m_WorldSize{ worldSize }
	, m_FlockSize{ flockSize }
	, m_TrimWorld { trimWorld }
	, m_pAgentToEvade{pAgentToEvade}
	, m_NeighborhoodRadius{ 15 }
	, m_NrOfNeighbors{0}
	, m_GridSize{25}
	, m_CellSpace{ new CellSpace(m_WorldSize, m_WorldSize, m_GridSize, m_GridSize, m_FlockSize) }
	, m_AgentPrevPos(m_FlockSize)
	
{
	m_PrevGridSize = m_GridSize;
	m_NeedReinitializeCellSpace = false;
	m_Agents.resize(m_FlockSize);
	InitFlock();
	m_Neighbors.resize(m_FlockSize-1);

	//TODO: initialize the flock and the memory pool
}

Flock::~Flock()
{
	//TODO: Cleanup any additional data

	SAFE_DELETE(m_pBlendedSteering);
	SAFE_DELETE(m_pPrioritySteering);

	SAFE_DELETE(m_pCohesionBehavior);
	SAFE_DELETE(m_pSeparationBehavior);
	SAFE_DELETE(m_pVelMatchBehavior);
	SAFE_DELETE(m_pSeekBehavior);
	SAFE_DELETE(m_pWanderBehavior);
	SAFE_DELETE(m_pEvadeBehavior);

	SAFE_DELETE(m_CellSpace);

	for(SteeringAgent* pAgent: m_Agents)
	{
		SAFE_DELETE(pAgent);
	}
	m_Agents.clear();
	m_Neighbors.clear();
	m_NrOfNeighbors = 0;
}

void Flock::Update(float deltaT)
{
	// TODO: update the flock
	// for every agent:
		// register the neighbors for this agent (-> fill the memory pool with the neighbors for the currently evaluated agent)
		// update the agent (-> the steeringbehaviors use the neighbors in the memory pool)
		// trim the agent to the world

	//create new cellspace before updating the rest
	if (m_NeedReinitializeCellSpace)
	{
		ReinitializeCellSpace();
		m_NeedReinitializeCellSpace = false;
	}

	TargetData evadeTarget{};
	evadeTarget.Position = m_pAgentToEvade->GetPosition();
	evadeTarget.LinearVelocity = m_pAgentToEvade->GetLinearVelocity();
	evadeTarget.AngularVelocity = m_pAgentToEvade->GetAngularVelocity();
	
	m_pEvadeBehavior->SetTarget(evadeTarget);

	for (int idx{};idx<m_Agents.size();++idx)
	{
		//Register every neighbour
		//RegisterNeighbors(m_Agents[idx]);
		m_CellSpace->AgentPositionChanged(m_Agents[idx], m_AgentPrevPos[idx]);
		m_AgentPrevPos[idx] = m_Agents[idx]->GetPosition();
		RegisterNeighbors(m_Agents[idx]);
		m_Agents[idx]->Update(deltaT);

		if (m_TrimWorld)
		{
			m_Agents[idx]->TrimToWorld(m_WorldSize);
		}

		//if (m_SpacePartitioning)
		//{
		//
		//	m_CellSpace->RegisterNeighbors(m_Agents[idx], m_NeighborhoodRadius);
		//	m_CellSpace->AgentPositionChanged(m_Agents[idx], m_AgentPrevPos[idx]);
		//	m_AgentPrevPos[idx] = m_Agents[idx]->GetPosition();
		//	
		//}
		//else
		//{
		//	RegisterNeighbors(m_Agents[idx]);
		//}
		//
		//if (m_TrimWorld)
		//{
		//	m_Agents[idx]->TrimToWorld(m_WorldSize);
		//}
	}

}

void Flock::Render(float deltaT)
{
	// TODO: Render all the agents in the flock
	if(m_FlockSize<=600)
	{
		for (SteeringAgent* pAgent : m_Agents)
		{
			pAgent->Render(deltaT);
		}
	}
	m_pAgentToEvade->Render(deltaT);



	// Create a rectangle around the first agent to highlight (for debugging)
	Elite::Vector2 agentPos = m_Agents[0]->GetPosition();
	float radius = m_NeighborhoodRadius;
	Elite::Rect highlightRect(agentPos - Elite::Vector2{ radius, radius }, radius * 2, radius * 2);

	
	if (m_DebugRender && !m_SpacePartitioning)
	{
		RenderNeighborhood();
	}
	else if (m_DebugRender && m_SpacePartitioning)
	{
		RenderNeighborhood();
		m_CellSpace->RenderCells(highlightRect, true);
		std::vector<Elite::Vector2> rectPoints = {
		{m_Agents[0]->GetPosition().x - m_NeighborhoodRadius, m_Agents[0]->GetPosition().y - m_NeighborhoodRadius},  // Bottom-left
		{m_Agents[0]->GetPosition().x + m_NeighborhoodRadius, m_Agents[0]->GetPosition().y - m_NeighborhoodRadius},  // Bottom-right
		{m_Agents[0]->GetPosition().x + m_NeighborhoodRadius, m_Agents[0]->GetPosition().y + m_NeighborhoodRadius},  // Top-right
		{m_Agents[0]->GetPosition().x - m_NeighborhoodRadius, m_Agents[0]->GetPosition().y + m_NeighborhoodRadius}   // Top-left
		};

		// Draw the bounding rectangle
		DEBUGRENDERER2D->DrawSolidPolygon(rectPoints.data(), rectPoints.size(), { 1, 1, 0 }, 0.5f);
		
	}
	else if (!m_DebugRender && m_SpacePartitioning)
	{
		m_CellSpace->RenderCells(highlightRect, false);
	}
	
		
}

void Flock::UpdateAndRenderUI()
{
	//Setup
	int menuWidth = 235;
	int const width = DEBUGRENDERER2D->GetActiveCamera()->GetWidth();
	int const height = DEBUGRENDERER2D->GetActiveCamera()->GetHeight();
	bool windowActive = true;
	ImGui::SetNextWindowPos(ImVec2((float)width - menuWidth - 10, 10));
	ImGui::SetNextWindowSize(ImVec2((float)menuWidth, (float)height - 20));
	ImGui::Begin("Gameplay Programming", &windowActive, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
	ImGui::PushAllowKeyboardFocus(false);

	//Elements
	ImGui::Text("CONTROLS");
	ImGui::Indent();
	ImGui::Text("LMB: place target");
	ImGui::Text("RMB: move cam.");
	ImGui::Text("Scrollwheel: zoom cam.");
	ImGui::Unindent();

	ImGui::Spacing();
	ImGui::Separator();
	ImGui::Spacing();
	ImGui::Spacing();

	ImGui::Text("STATS");
	ImGui::Indent();
	ImGui::Text("%.3f ms/frame", 1000.0f / ImGui::GetIO().Framerate);
	ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);
	ImGui::Unindent();

	ImGui::Spacing();
	ImGui::Separator();
	ImGui::Spacing();

	ImGui::Text("Flocking");
	ImGui::Spacing();

	//TODO: implement ImGUI checkboxes for debug rendering here
	//ImGui::Checkbox("Debug Rendering", &m_DebugRender);
	ImGui::Checkbox("Debug Rendering", &m_DebugRender);
	ImGui::Checkbox("Space Partitioning", &m_SpacePartitioning);

	if (m_SpacePartitioning)
	{
		if (ImGui::SliderInt("Grid Size", &m_GridSize, 5, 50))
		{
			if (m_GridSize != m_PrevGridSize)
			{
				m_NeedReinitializeCellSpace = true; // Mark for reinitialization
			}
		}
	}


	ImGui::Text("Behavior Weights");
	ImGui::Spacing();
	ImGui::Spacing();
	ImGui::Spacing();

	
	ImGui::Spacing();
	ImGui::Spacing();
	ImGui::Spacing();
	ImGui::SliderFloat("Cohesion", &m_pBlendedSteering->GetWeightedBehaviorsRef()[0].weight, 0.f, 1.f, "%.2");
	ImGui::SliderFloat("Seperation", &m_pBlendedSteering->GetWeightedBehaviorsRef()[1].weight, 0.f, 1.f, "%.2");
	ImGui::SliderFloat("Velocity Match", &m_pBlendedSteering->GetWeightedBehaviorsRef()[2].weight, 0.f, 1.f, "%.2");
	ImGui::SliderFloat("Seek", &m_pBlendedSteering->GetWeightedBehaviorsRef()[3].weight, 0.f, 1.f, "%.2");
	ImGui::SliderFloat("Wander", &m_pBlendedSteering->GetWeightedBehaviorsRef()[4].weight, 0.f, 1.f, "%.2");

	//TODO: implement ImGUI sliders for steering behavior weights here
	//End
	ImGui::PopAllowKeyboardFocus();
	ImGui::End();
	
}

void Flock::RenderNeighborhood()
{
	// TODO: Implement
	// Register the neighbors for the first agent in the flock
	// DebugRender the neighbors in the memory pool
	//m_Agents[0]->SetDebugRenderingEnabled(true);

	DEBUGRENDERER2D->DrawCircle(m_Agents[0]->GetPosition(), m_NeighborhoodRadius, { 0,1,0 }, 0);
	DEBUGRENDERER2D->DrawCircle(m_Agents[0]->GetPosition(), m_Agents[0]->GetRadius(), {0,1,0}, 0);
	DEBUGRENDERER2D->DrawSolidCircle(m_Agents[0]->GetPosition(), m_Agents[0]->GetRadius(), m_Agents[0]->GetDirection(), {0,1,0}, 0);
	
	

	for (SteeringAgent* pOtherAgent : m_Agents)
	{
		//Check if not itself
		if (m_Agents[0] == pOtherAgent)
			continue;
	
		const float distance = DistanceSquared(m_Agents[0]->GetPosition(), pOtherAgent->GetPosition());
	
		if (distance < (m_NeighborhoodRadius * m_NeighborhoodRadius))
		{
			DEBUGRENDERER2D->DrawCircle(pOtherAgent->GetPosition(), pOtherAgent->GetRadius(), {0,1,0}, 0);
	
		}
			
	
	}
	

	
}


void Flock::RegisterNeighbors(SteeringAgent* const pAgent)
{
	// TODO: Implement
	
	m_NrOfNeighbors = 0;

	if (m_SpacePartitioning)
	{
		m_CellSpace->RegisterNeighbors(pAgent, m_NeighborhoodRadius);
		m_NrOfNeighbors = m_CellSpace->GetNrOfNeighbors();
		m_Neighbors = m_CellSpace->GetNeighbors();
	}
	if (!m_SpacePartitioning)
	{
		for (SteeringAgent* pOtherAgent : m_Agents)
		{
			//Check if not itself
			if (pAgent == pOtherAgent)
				continue;

			const float distance = DistanceSquared(pAgent->GetPosition(), pOtherAgent->GetPosition());

			if (distance < (m_NeighborhoodRadius * m_NeighborhoodRadius))
			{
				m_Neighbors[m_NrOfNeighbors] = pOtherAgent;
				++m_NrOfNeighbors;
			}
		}
	}
	
}

Vector2 Flock::GetAverageNeighborPos() const
{
	Vector2 avgPosition = Elite::ZeroVector2;

	// TODO: Implement
	for (int idx{}; idx < m_NrOfNeighbors; ++idx)
	{
		avgPosition += m_Neighbors[idx]->GetPosition();
	}
	avgPosition /= static_cast<float>(m_NrOfNeighbors);

	return avgPosition;
}

Vector2 Flock::GetAverageNeighborVelocity() const
{
	Vector2 avgVelocity = Elite::ZeroVector2;
	
	// TODO: Implement
	for (int idx{}; idx < m_NrOfNeighbors; ++idx)
	{
		avgVelocity += m_Neighbors[idx]->GetLinearVelocity();
	}
	avgVelocity /= static_cast<float>(m_NrOfNeighbors);

	return avgVelocity;
}
void Flock::SetTarget_Seek(const TargetData& target)
{
	// TODO: Implement
	m_pSeekBehavior->SetTarget(target);
}

float* Flock::GetWeight(ISteeringBehavior* pBehavior) 
{
	if (m_pBlendedSteering)
	{
		std::vector<BlendedSteering::WeightedBehavior>& weightedBehaviors = m_pBlendedSteering->GetWeightedBehaviorsRef();
		auto it = find_if(weightedBehaviors.begin(),
			weightedBehaviors.end(),
			[pBehavior](const BlendedSteering::WeightedBehavior& el)
			{
				return el.pBehavior == pBehavior;
			}
		);

		if(it!= weightedBehaviors.end())
			return &it->weight;
	}

	return nullptr;
}

void Flock::ReinitializeCellSpace()
{
	SAFE_DELETE(m_CellSpace);

	m_CellSpace = new CellSpace(m_WorldSize, m_WorldSize, m_GridSize, m_GridSize, m_FlockSize);

	for (SteeringAgent* pAgent : m_Agents)
	{
		m_CellSpace->AddAgent(pAgent);
	}

	m_PrevGridSize = m_GridSize;
}

void Flock::InitFlock()
{
	m_pCohesionBehavior = new Cohesion(this);
	m_pSeparationBehavior = new Separation(this);
	m_pVelMatchBehavior = new VelocityMatch(this);
	m_pSeekBehavior = new Seek();
	m_pWanderBehavior = new Wander();
	m_pEvadeBehavior = new Evade(20.f);

	m_pBlendedSteering = new BlendedSteering(
		{
		{m_pCohesionBehavior, 0.2f},
		{m_pSeparationBehavior, 0.3f},
		{m_pVelMatchBehavior, 0.2f},
		{m_pSeekBehavior, 0.1f},
		{m_pWanderBehavior, 0.2f}
		});

	m_pPrioritySteering = new PrioritySteering({ m_pEvadeBehavior, m_pBlendedSteering });
	

	for (int idx{}; idx < m_FlockSize; ++idx)
	{
		
		const float x = Elite::RandomFloat(0.f, 1.f) * m_WorldSize;
		const float y= Elite::RandomFloat(0.f, 1.f) * m_WorldSize;

		SteeringAgent* pAgent = new SteeringAgent();
		pAgent->SetPosition(Elite::Vector2{ x, y });
		pAgent->SetSteeringBehavior(m_pPrioritySteering);
		pAgent->SetMaxLinearSpeed(15.0f);
		pAgent->SetAutoOrient(true);
		//pAgent->SetBodyColor({ 1, 1, 0, 0 });
		pAgent->SetMass(1.0f);

		//set previousPos
		m_AgentPrevPos[idx] = pAgent->GetPosition();

		//add to flock
		m_Agents[idx] = pAgent;
		std::cout << idx << std::endl;

		//add to cellSpace
		m_CellSpace->AddAgent(pAgent);

	}

}
