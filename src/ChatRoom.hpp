#pragma once
#include <vector>
#include <string>
#include <mutex>
#include <memory>
#include <deque>

class ClientHandler;

class ChatRoom {
public:
    void addClient(std::shared_ptr<ClientHandler> client);
    void removeClient(std::shared_ptr<ClientHandler> client);
    void broadcastMessage(const std::string& message, int senderSocket);
    void sendHistoryToClient(std::shared_ptr<ClientHandler> client);
    bool sendPrivateMessage(const std::string& sender, const std::string& recipientName, const std::string& message);
    std::vector<std::string> getOnlineUsers();
private:
    std::vector<std::shared_ptr<ClientHandler>> m_clients;
    std::mutex m_mutex;
    std::deque<std::string> m_messageHistory;
    const size_t MAX_HISTORY_SIZE = 10;
};