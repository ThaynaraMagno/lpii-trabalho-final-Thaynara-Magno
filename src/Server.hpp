#pragma once
#include "ClientHandler.hpp"
#include "ChatRoom.hpp"
#include <vector>
#include <thread>
#include <memory>
#include <mutex>

class Server {
public:
    Server(int port);
    ~Server();
    void start();
    void stop();
private:
    void setup();
    void acceptLoop();
    void joinThreads();
    int m_port;
    int m_serverSocket;
    volatile bool m_isRunning;
    ChatRoom m_chatRoom;
    std::vector<std::thread> m_clientThreads;
    std::mutex m_threadMutex;
};