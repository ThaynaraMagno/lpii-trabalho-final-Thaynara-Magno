#include "Server.hpp"
#include "Logger.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <iostream>

Server::Server(int port) : m_port(port), m_isRunning(false) {
    setup();
}
Server::~Server() {
    if (m_isRunning) {
        stop();
    }
    close(m_serverSocket);
}
void Server::setup() {
    m_serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (m_serverSocket == -1) {
        Logger::getInstance().log("Falha ao criar socket do servidor.", LogLevel::ERROR);
        exit(EXIT_FAILURE);
    }
    int opt = 1;
    setsockopt(m_serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(m_port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    if (bind(m_serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        Logger::getInstance().log("Falha ao fazer bind na porta " + std::to_string(m_port), LogLevel::ERROR);
        exit(EXIT_FAILURE);
    }
}
void Server::start() {
    if (listen(m_serverSocket, 10) < 0) {
        Logger::getInstance().log("Falha ao escutar no socket.", LogLevel::ERROR);
        exit(EXIT_FAILURE);
    }
    m_isRunning = true;
    Logger::getInstance().log("Servidor iniciado na porta " + std::to_string(m_port) + ". Pressione Ctrl+C para desligar.");
    acceptLoop();
    joinThreads();
}
void Server::acceptLoop() {
    while (m_isRunning) {
        int clientSocket = accept(m_serverSocket, nullptr, nullptr);
        if (clientSocket < 0) {
            if (m_isRunning) Logger::getInstance().log("Falha ao aceitar ligação.", LogLevel::WARNING);
            continue;
        }
        Logger::getInstance().log("Nova ligação aceite. Socket: " + std::to_string(clientSocket));
        auto clientHandler = std::make_shared<ClientHandler>(clientSocket, m_chatRoom);
        m_chatRoom.addClient(clientHandler);
        std::lock_guard<std::mutex> lock(m_threadMutex);
        m_clientThreads.emplace_back(&ClientHandler::handleClient, clientHandler);
    }
}
void Server::stop() {
    if (!m_isRunning) return;
    m_isRunning = false;
    shutdown(m_serverSocket, SHUT_RDWR);
    Logger::getInstance().log("Servidor a preparar-se para desligar...");
}
void Server::joinThreads() {
    Logger::getInstance().log("A aguardar que as threads dos clientes terminem...");
    for (auto& t : m_clientThreads) {
        if (t.joinable()) {
            t.join();
        }
    }
    m_clientThreads.clear();
    Logger::getInstance().log("Todas as threads dos clientes terminaram.");
}