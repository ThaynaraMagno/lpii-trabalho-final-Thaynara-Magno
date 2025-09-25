//gerente pessoal

#pragma once

#include <string>
#include <memory> // Para std::enable_shared_from_this

// Forward declaration para evitar dependência circular com ChatRoom
class ChatRoom; 

class ClientHandler : public std::enable_shared_from_this<ClientHandler> {
public:
    // Construtor: Associa este handler a um socket de cliente e a uma sala de chat.
    ClientHandler(int clientSocket, ChatRoom& room);

    // Destrutor: Limpa a conexão com o cliente.
    ~ClientHandler();

    // O método principal que será executado na thread deste cliente.
    // Fica em loop lendo mensagens do cliente.
    void handleClient();

    // Envia uma mensagem diretamente para este cliente.
    void sendMessage(const std::string& message);

    // Retorna o socket descriptor deste cliente.
    int getSocket() const;

private:
    int m_clientSocket;          // O "telefone" para falar com este cliente específico
    ChatRoom& m_chatRoom;        // Referência para a sala de chat principal
    std::string m_username;      // Nome do usuário (pode ser implementado depois)
};