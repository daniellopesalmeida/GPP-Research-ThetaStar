#pragma once
//-----------------------------------------------------------------
// Includes & Forward Declarations
//-----------------------------------------------------------------
#include "framework/EliteInterfaces/EIApp.h"
#include "projects/Movement/SteeringBehaviors/Steering/SteeringBehaviors.h"

class SteeringAgent;
class BlendedSteering;
class PrioritySteering;

//-----------------------------------------------------------------
// Application
//-----------------------------------------------------------------
class App_CombinedSteering final : public IApp
{
public:
	//Constructor & Destructor
	App_CombinedSteering() = default;
	virtual ~App_CombinedSteering() final;

	//App Functions
	void Start() override;
	void Update(float deltaTime) override;
	void Render(float deltaTime) const override;

private:
	//Datamembers
	TargetData m_MouseTarget = {};
	bool m_UseMouseTarget = false;
	bool m_VisualizeMouseTarget = true;
	
	bool m_CanDebugRender = false;
	bool m_TrimWorld = true;
	float m_TrimWorldSize = 50.f;

	//shared 
	Wander* m_pWander = nullptr;


	//blended steering
	SteeringAgent* m_pDrunkAgent = nullptr;
	Seek* m_pSeek = nullptr;
	BlendedSteering* m_pBlendedSteering = nullptr;

	//priority steering
	SteeringAgent* m_pEvadeAgent = nullptr;
	Evade* m_pEvade = nullptr;
	PrioritySteering* m_pPrioritySteering = nullptr;

};