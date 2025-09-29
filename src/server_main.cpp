

#include "Server.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    // Verifica se a porta foi passada como argumento
    if (argc < 2) {
        std::cerr << "Uso: ./chat_server <porta>" << std::endl;
        return 1;
    }

    int port = std::stoi(argv[1]);

    Server server(port);
    server.start(); // O método start() contém o loop infinito

    return 0;
}