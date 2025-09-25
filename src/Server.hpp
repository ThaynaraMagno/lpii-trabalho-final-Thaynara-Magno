//o porteiro

#pragma once

#include "ClientHandler.hpp"
#include "ChatRoom.hpp"
#include <vector>
#include <thread>
#include <memory> // Para std::shared_ptr

class Server {
public:
    // Construtor: Inicializa o servidor na porta especificada.
    Server(int port);

    // Destrutor: Garante que o servidor seja desligado corretamente.
    ~Server();

    // Inicia o loop principal do servidor para aceitar clientes.
    void start();

    // Sinaliza para o servidor parar de aceitar conexões e desligar.
    void stop();

private:
    // Configura o socket do servidor.
    void setup();

    // O loop principal que fica aguardando por novas conexões de clientes.
    void acceptLoop();

    int m_port;                // A porta de rede que o servidor vai usar (ex: 8080)
    int m_serverSocket;        // O "ouvinte" principal do servidor
    bool m_isRunning;          // Controla se o loop do servidor deve continuar rodando
    ChatRoom m_chatRoom;       // A sala de chat compartilhada por todos os clientes
    std::vector<std::thread> m_clientThreads; // Lista de threads, uma para cada cliente
};