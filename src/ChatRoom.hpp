
//Sala de conferencia
#pragma once

#include <vector>
#include <string>
#include <mutex>
#include <memory> // Para std::shared_ptr

// Forward declaration para evitar dependência circular com ClientHandler
class ClientHandler;

class ChatRoom {
public:
    // Adiciona um novo cliente à sala de chat.
    // Esta operação deve ser protegida por mutex!
    void addClient(std::shared_ptr<ClientHandler> client);

    // Remove um cliente da sala de chat (quando ele se desconecta).
    // Esta operação também deve ser protegida por mutex!
    void removeClient(std::shared_ptr<ClientHandler> client);

    // Envia uma mensagem para todos os clientes na sala, exceto o remetente.
    // Esta é a função de broadcast e também precisa de um mutex.
    void broadcastMessage(const std::string& message, int senderSocket);

private:
    std::vector<std::shared_ptr<ClientHandler>> m_clients; // Lista de todos os clientes conectados
    std::mutex m_mutex;                                    // O cadeado para proteger a lista de clientes
};