#include "Server.hpp"
#include <iostream>
#include <signal.h>
#include <memory>

std::unique_ptr<Server> server_ptr;

void signalHandler(int signum) {
    std::cout << "\nSinal de interrupção (Ctrl+C) recebido. A desligar o servidor de forma graciosa..." << std::endl;
    if (server_ptr) {
        server_ptr->stop();
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: ./chat_server <porta>" << std::endl;
        return 1;
    }
    signal(SIGINT, signalHandler);
    int port = std::stoi(argv[1]);
    server_ptr = std::make_unique<Server>(port);
    server_ptr->start();
    std::cout << "Servidor desligado com sucesso." << std::endl;
    return 0;
}