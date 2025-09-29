#include "ChatRoom.hpp"
#include "ClientHandler.hpp"
#include "Logger.hpp"

void ChatRoom::addClient(std::shared_ptr<ClientHandler> client) {
    // Usa lock_guard para garantir que o mutex seja liberado automaticamente
    std::lock_guard<std::mutex> lock(m_mutex);
    m_clients.push_back(client);
    Logger::getInstance().log("Novo cliente adicionado à sala. Total: " + std::to_string(m_clients.size()));
}

void ChatRoom::removeClient(std::shared_ptr<ClientHandler> client) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // Encontra e remove o cliente da lista
    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        if ((*it)->getSocket() == client->getSocket()) {
            m_clients.erase(it);
            break;
        }
    }
    Logger::getInstance().log("Cliente removido. Total: " + std::to_string(m_clients.size()));
}

void ChatRoom::broadcastMessage(const std::string& message, int senderSocket) {
    std::lock_guard<std::mutex> lock(m_mutex);
    Logger::getInstance().log("Broadcast da mensagem: " + message);
    
    // Envia a mensagem para todos os clientes, exceto para quem enviou
    for (const auto& client : m_clients) {
        if (client->getSocket() != senderSocket) {
            client->sendMessage(message);
        }
    }
}