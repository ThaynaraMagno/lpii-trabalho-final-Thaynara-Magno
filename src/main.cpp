#include "Logger.hpp"
#include <thread>
#include <vector>
#include <string>

// Função que cada thread irá executar
void log_work(int thread_id) {
    for (int i = 0; i < 100; ++i) {
        std::string message = "Mensagem " + std::to_string(i) + " da Thread " + std::to_string(thread_id);
        Logger::getInstance().log(message);
    }
}

int main() {
    const int num_threads = 10;
    std::vector<std::thread> threads;

    Logger::getInstance().log("Iniciando teste de log com " + std::to_string(num_threads) + " threads.", LogLevel::INFO);

    // Cria e inicia as threads
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(log_work, i + 1);
    }

    // Espera todas as threads terminarem
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }

    Logger::getInstance().log("Teste de log finalizado.", LogLevel::INFO);

    std::cout << "Teste concluído. Verifique o arquivo 'server_log.txt'." << std::endl;

    return 0;
}