#include "ClientHandler.hpp"
#include "ChatRoom.hpp"
#include "Logger.hpp"
#include <unistd.h>
#include <sys/socket.h>
#include <iostream>
#include <string>

ClientHandler::ClientHandler(int clientSocket, ChatRoom& room)
    : m_clientSocket(clientSocket), m_chatRoom(room) {}

ClientHandler::~ClientHandler() {
    close(m_clientSocket);
}

void ClientHandler::handleClient() {
    char buffer[4096];
    std::string partial_message;

    // Loop para ler os dados do socket
    while (true) {
        int bytesRead = recv(m_clientSocket, buffer, sizeof(buffer) - 1, 0);

        if (bytesRead <= 0) {
            // Cliente desconectado ou erro
            if (!m_username.empty()) {
                m_chatRoom.broadcastMessage("[SERVIDOR]: " + m_username + " saiu do chat.", -1);
                Logger::getInstance().log("Utilizador " + m_username + " desconectado.");
            }
            m_chatRoom.removeClient(shared_from_this());
            break;
        }

        buffer[bytesRead] = '\0';
        partial_message += buffer;

        // Procura por mensagens completas (terminadas em '\n')
        size_t pos;
        while ((pos = partial_message.find('\n')) != std::string::npos) {
            std::string complete_message = partial_message.substr(0, pos);
            partial_message.erase(0, pos + 1);

            if (m_username.empty()) {
                // A primeira mensagem é sempre o nome de utilizador
                m_username = complete_message;
                m_chatRoom.broadcastMessage("[SERVIDOR]: " + m_username + " entrou no chat.", -1);
                Logger::getInstance().log("Utilizador " + m_username + " ligado com socket " + std::to_string(m_clientSocket));
            } else {
                // As mensagens seguintes são do chat
                if (!complete_message.empty()) {
                    std::string fullMessage = "[" + m_username + "]: " + complete_message;
                    m_chatRoom.broadcastMessage(fullMessage, m_clientSocket);
                }
            }
        }
    }
}

void ClientHandler::sendMessage(const std::string& message) {
    // Adicionamos '\n' aqui para garantir que o cliente sempre recebe linhas completas
    std::string formatted_message = message + "\n";
    send(m_clientSocket, formatted_message.c_str(), formatted_message.length(), 0);
}

int ClientHandler::getSocket() const {
    return m_clientSocket;
}