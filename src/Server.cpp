#include "Server.hpp"
#include "Logger.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h> // para close()
#include <iostream>

Server::Server(int port) : m_port(port), m_isRunning(false) {
    setup();
}

Server::~Server() {
    stop();
    close(m_serverSocket);
}

void Server::setup() {
    m_serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (m_serverSocket == -1) {
        Logger::getInstance().log("Falha ao criar socket do servidor.", LogLevel::ERROR);
        exit(1);
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(m_port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(m_serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        Logger::getInstance().log("Falha ao fazer bind na porta " + std::to_string(m_port), LogLevel::ERROR);
        exit(1);
    }
}

void Server::start() {
    if (listen(m_serverSocket, 10) < 0) {
        Logger::getInstance().log("Falha ao escutar no socket.", LogLevel::ERROR);
        exit(1);
    }

    m_isRunning = true;
    Logger::getInstance().log("Servidor iniciado na porta " + std::to_string(m_port));

    acceptLoop();
}

void Server::acceptLoop() {
    while (m_isRunning) {
        sockaddr_in clientAddr;
        socklen_t clientLen = sizeof(clientAddr);
        int clientSocket = accept(m_serverSocket, (struct sockaddr*)&clientAddr, &clientLen);

        if (clientSocket < 0) {
            Logger::getInstance().log("Falha ao aceitar conexão.", LogLevel::WARNING);
            continue;
        }

        Logger::getInstance().log("Nova conexão aceita. Socket: " + std::to_string(clientSocket));

        auto clientHandler = std::make_shared<ClientHandler>(clientSocket, m_chatRoom);
        m_chatRoom.addClient(clientHandler);

        m_clientThreads.emplace_back(&ClientHandler::handleClient, clientHandler);
        m_clientThreads.back().detach(); // Threads independentes
    }
}

void Server::stop() {
    m_isRunning = false;
    // Lógica para fechar as threads de forma graciosa pode ser adicionada aqui
}