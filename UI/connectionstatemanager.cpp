#include "ConnectionStateManager.h"

bool ConnectionStateManager::update(bool connected)
{
    State newState = connected ? State::Connected : State::Disconnected;

    if (m_initialized && m_state == newState)
        return false;

    m_state = newState;
    m_initialized = true;

    return true;
}

ConnectionStateManager::State ConnectionStateManager::state() const
{
    return m_state;
}