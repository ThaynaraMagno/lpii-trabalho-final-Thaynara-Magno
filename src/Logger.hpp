#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include <memory>

// Níveis de Log para organização
enum class LogLevel {
    INFO,
    WARNING,
    ERROR
};

class Logger {
public:
    // Método para obter a instância única (Singleton)
    static Logger& getInstance();

    // Método principal para registrar mensagens
    void log(const std::string& message, LogLevel level = LogLevel::INFO);

    // Desabilitar cópia e atribuição para garantir o padrão Singleton
    Logger(const Logger&) = delete;
    void operator=(const Logger&) = delete;

private:
    // Construtor privado
    Logger(); 
    // Destrutor
    ~Logger();

    std::ofstream m_logFile;
    std::mutex m_mutex; // O mutex para proteger o acesso ao arquivo

    // Converte o nível de log para uma string
    std::string levelToString(LogLevel level);
};