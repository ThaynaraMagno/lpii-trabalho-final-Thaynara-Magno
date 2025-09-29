#include "ChatRoom.hpp"
#include "ClientHandler.hpp"
#include "Logger.hpp"

void ChatRoom::addClient(std::shared_ptr<ClientHandler> client) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_clients.push_back(client);
    Logger::getInstance().log("Novo cliente adicionado. Total: " + std::to_string(m_clients.size()));
}
void ChatRoom::removeClient(std::shared_ptr<ClientHandler> client) {
    std::lock_guard<std::mutex> lock(m_mutex);
    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        if ((*it)->getSocket() == client->getSocket()) { m_clients.erase(it); break; }
    }
    Logger::getInstance().log("Cliente removido. Total: " + std::to_string(m_clients.size()));
}
void ChatRoom::broadcastMessage(const std::string& message, int senderSocket) {
    std::lock_guard<std::mutex> lock(m_mutex);
    Logger::getInstance().log("Broadcast: " + message);
    m_messageHistory.push_back(message);
    if (m_messageHistory.size() > MAX_HISTORY_SIZE) { m_messageHistory.pop_front(); }
    for (const auto& client : m_clients) {
        if (client->getSocket() != senderSocket) { client->sendMessage(message); }
    }
}
void ChatRoom::sendHistoryToClient(std::shared_ptr<ClientHandler> client) {
    std::lock_guard<std::mutex> lock(m_mutex);
    client->sendMessage("[SERVIDOR]: Bem-vindo! A ver o histórico recente...");
    for (const auto& msg : m_messageHistory) { client->sendMessage(msg); }
    client->sendMessage("[SERVIDOR]: Fim do histórico.");
}
bool ChatRoom::sendPrivateMessage(const std::string& sender, const std::string& recipientName, const std::string& message) {
    std::lock_guard<std::mutex> lock(m_mutex);
    for (const auto& client : m_clients) {
        if (client->getUsername() == recipientName) {
            client->sendMessage("[Privado de " + sender + "]: " + message);
            return true;
        }
    }
    return false;
}
std::vector<std::string> ChatRoom::getOnlineUsers() {
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<std::string> userList;
    for (const auto& client : m_clients) {
        if (!client->getUsername().empty()) { userList.push_back(client->getUsername()); }
    }
    return userList;
}