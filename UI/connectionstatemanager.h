#pragma once

class ConnectionStateManager
{
public:
    enum class State
    {
        Disconnected,
        Connected
    };

    // 状態更新（変化したらtrueにする）
    bool update(bool connected);

    State state() const;

private:
    State m_state = State::Disconnected;
    bool m_initialized = false;
};