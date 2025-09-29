#include "ClientHandler.hpp"
#include "ChatRoom.hpp"
#include "Logger.hpp"
#include <unistd.h>
#include <sys/socket.h>
#include <iostream>
#include <string>
#include <sstream>

ClientHandler::ClientHandler(int c, ChatRoom& r) : m_clientSocket(c), m_chatRoom(r) {}
ClientHandler::~ClientHandler() { close(m_clientSocket); }
std::string ClientHandler::getUsername() const { return m_username; }
int ClientHandler::getSocket() const { return m_clientSocket; }

void ClientHandler::handleClient() {
    char buffer[4096];
    std::string partial_message;
    while (true) {
        int bytesRead = recv(m_clientSocket, buffer, sizeof(buffer), 0);
        if (bytesRead <= 0) {
            if (!m_username.empty()) {
                m_chatRoom.broadcastMessage("[SERVIDOR]: " + m_username + " saiu.", -1);
                Logger::getInstance().log("Utilizador " + m_username + " desconectado.");
            }
            m_chatRoom.removeClient(shared_from_this());
            break;
        }
        partial_message.append(buffer, bytesRead);
        size_t pos;
        while ((pos = partial_message.find('\n')) != std::string::npos) {
            std::string command = partial_message.substr(0, pos);
            partial_message.erase(0, pos + 1);
            if (m_username.empty()) {
                m_username = command;
                m_chatRoom.sendHistoryToClient(shared_from_this());
                m_chatRoom.broadcastMessage("[SERVIDOR]: " + m_username + " entrou no chat.", -1);
                Logger::getInstance().log("Utilizador " + m_username + " ligado.");
            } else {
                if (command.empty()) continue;
                if (command[0] == '/') {
                    std::istringstream iss(command);
                    std::string cmd, recipient, msg;
                    iss >> cmd;
                    if (cmd == "/w" || cmd == "/whisper") {
                        iss >> recipient;
                        std::getline(iss, msg);
                        if (!msg.empty() && msg[0] == ' ') msg = msg.substr(1);
                        if (!recipient.empty() && !msg.empty()) {
                            if (!m_chatRoom.sendPrivateMessage(m_username, recipient, msg)) {
                                sendMessage("[SERVIDOR]: Utilizador '" + recipient + "' não encontrado.");
                            } else {
                                sendMessage("[Você para " + recipient + "]: " + msg);
                            }
                        } else {
                            sendMessage("[SERVIDOR]: Uso: /w <utilizador> <mensagem>");
                        }
                    } else if (cmd == "/list") {
                        auto users = m_chatRoom.getOnlineUsers();
                        std::string userListStr = "Online (" + std::to_string(users.size()) + "): ";
                        for (size_t i = 0; i < users.size(); ++i) userListStr += users[i] + (i == users.size() - 1 ? "" : ", ");
                        sendMessage("[SERVIDOR]: " + userListStr);
                    } else {
                        sendMessage("[SERVIDOR]: Comando desconhecido. Use /w ou /list.");
                    }
                } else {
                    m_chatRoom.broadcastMessage("[" + m_username + "]: " + command, m_clientSocket);
                }
            }
        }
    }
}

void ClientHandler::sendMessage(const std::string& message) {
    std::string formatted_message = message + "\n";
    send(m_clientSocket, formatted_message.c_str(), formatted_message.length(), 0);
}