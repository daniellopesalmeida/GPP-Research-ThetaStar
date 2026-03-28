//=== General Includes ===
#include "stdafx.h"

using namespace Elite;

FiniteStateMachine::FiniteStateMachine(FSMState* const startState, Blackboard* const pBlackboard)
    : m_pCurrentState(nullptr),
    m_pBlackboard(pBlackboard)
{
    ChangeState(startState);
}

FiniteStateMachine::~FiniteStateMachine()
{
    SAFE_DELETE(m_pBlackboard);
}

void FiniteStateMachine::AddTransition(FSMState* const startState, FSMState* const toState, FSMCondition* const condition)
{
    auto it = m_Transitions.find(startState);
    if (it == m_Transitions.end())
    {
        m_Transitions[startState] = Transitions();
    }
   
    m_Transitions[startState].push_back(std::make_pair(condition, toState));
}

void FiniteStateMachine::Update(float deltaTime)
{
    // FSM TODO:
    //TODO 4: Look if 1 or more condition exists for the current state that we are in
    //Tip: Check the transitions map for a TransitionState pair    
    auto currentTransition = m_Transitions.find(m_pCurrentState);

    //TODO 5: if a TransitionState exists
    if (currentTransition != m_Transitions.end())
    {
        //TODO 6: Loop over all the TransitionState pairs
        for (auto& transitionPair : currentTransition->second)
        {
            //TODO 7: If the Evaluate function of the FSMCondition returns true => transition to the new corresponding state
            FSMCondition* condition = transitionPair.first;
            FSMState* nextState = transitionPair.second;
            if (condition->Evaluate(m_pBlackboard))
            {
                ChangeState(nextState);
                break; // Only transition to one state per update
            }
        }
    }
    //TODO 8: Update the current state (if one exists)
    if (m_pCurrentState)
    {
        m_pCurrentState->Update(m_pBlackboard, deltaTime);
    }
}

Blackboard* const FiniteStateMachine::GetBlackboard() const
{
    return m_pBlackboard;
}

void FiniteStateMachine::ChangeState(FSMState* const newState)
{
    // FSM TODO:
    //TODO 1. If currently in a state => make sure the OnExit of that state gets called
    if (m_pCurrentState != nullptr)
    {
        m_pCurrentState->OnExit(m_pBlackboard);
    }

    //TODO 2. Change the current state to the new state
    m_pCurrentState = newState;

    //TODO 3. Call the OnEnter of the new state 
    m_pCurrentState->OnEnter(m_pBlackboard);
}
