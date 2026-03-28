#ifndef SANDBOX_AGENT_H
#define SANDBOX_AGENT_H
#include "projects/Shared/BaseAgent.h"

class SandboxAgent:public BaseAgent
{
public:
	SandboxAgent();
	~SandboxAgent() = default;

	//Functions
	void Update(float dt) override;
	void Render(float dt) override;

	void SetTarget(const Elite::Vector2& target) { m_Target = target; }
	void SetCurrentBehavior(int index)
	{
		m_CurrentBehavior = index;
		if ((m_CurrentBehavior < 0))
		{
			m_CurrentBehavior = 0;
		}
		else if (m_CurrentBehavior>1)
			m_CurrentBehavior = 1;
	}
	int GetCurrentBehavior() const { return m_CurrentBehavior; }

private:

	//Functions
	void AutoOrient();
	void KinematicsSeekAndArrive() const;
	void KinematicsWander() const;

	//Members
	Elite::Vector2 m_Target = {};

	int m_CurrentBehavior = 0;
};
#endif