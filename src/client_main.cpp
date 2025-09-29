#include <iostream>
#include <string>
#include <thread>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstdio> // Para perror

// Função para receber mensagens do servidor e imprimir na tela
void receive_messages(int client_socket) {
    char buffer[4096];
    while (true) {
        int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            std::cout << "\n[Conexão perdida com o servidor. Prima Enter para sair.]" << std::endl;
            break;
        }
        buffer[bytes_received] = '\0';
        // A '\r' move o cursor para o início da linha, limpando-a antes de escrever a nova mensagem
        std::cout << "\r" << buffer << std::flush;
        std::cout << "Você: " << std::flush; // Mostra novamente o prompt para o utilizador
    }
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Uso: ./chat_client <ip_servidor> <porta> <username>" << std::endl;
        return 1;
    }

    std::string server_ip = argv[1];
    int port = std::stoi(argv[2]);
    std::string username = argv[3];

    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        perror("Erro ao criar socket do cliente");
        return 1;
    }

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr);

    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Erro ao ligar ao servidor"); // MENSAGEM DE ERRO MELHORADA
        close(client_socket);
        return 1;
    }

    std::cout << "Ligado ao servidor! Pode começar a enviar mensagens." << std::endl;

    // Enviar o nome de utilizador primeiro, com '\n'
    std::string username_msg = username + "\n";
    send(client_socket, username_msg.c_str(), username_msg.length(), 0);

    // Iniciar uma thread para receber mensagens
    std::thread receiver_thread(receive_messages, client_socket);
    receiver_thread.detach();

    // Loop principal para enviar mensagens
    std::string line;
    std::cout << "Você: " << std::flush;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            std::cout << "Você: " << std::flush;
            continue;
        };
        line += "\n"; // Adicionar o '\n' no final da mensagem
        send(client_socket, line.c_str(), line.length(), 0);
        std::cout << "Você: " << std::flush; // Mostra o prompt após enviar
    }

    close(client_socket);
    return 0;
}