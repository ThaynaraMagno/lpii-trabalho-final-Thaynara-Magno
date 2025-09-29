#pragma once
#include <string>
#include <memory>

class ChatRoom; 

class ClientHandler : public std::enable_shared_from_this<ClientHandler> {
public:
    ClientHandler(int clientSocket, ChatRoom& room);
    ~ClientHandler();
    void handleClient();
    void sendMessage(const std::string& message);
    int getSocket() const;
    std::string getUsername() const;
private:
    int m_clientSocket;
    ChatRoom& m_chatRoom;
    std::string m_username;
};