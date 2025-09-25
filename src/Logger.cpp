#include "Logger.hpp"
#include <chrono>
#include <iomanip>
#include <ctime>

Logger& Logger::getInstance() {
    static Logger instance; // Instância estática, criada apenas uma vez
    return instance;
}

Logger::Logger() {
    // Abre o arquivo de log no modo append (adicionar ao final)
    m_logFile.open("server_log.txt", std::ios::app | std::ios::out);
    if (!m_logFile.is_open()) {
        std::cerr << "Falha ao abrir o arquivo de log." << std::endl;
    }
}

Logger::~Logger() {
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
}

void Logger::log(const std::string& message, LogLevel level) {
    // std::lock_guard garante que o mutex será liberado quando o escopo terminar
    // (mesmo que ocorra uma exceção)
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_logFile.is_open()) {
        // Pega o tempo atual para adicionar ao log
        auto now = std::chrono::system_clock::now();
        auto time_t_now = std::chrono::system_clock::to_time_t(now);
        
        m_logFile << std::put_time(std::localtime(&time_t_now), "%Y-%m-%d %H:%M:%S")
                  << " [" << levelToString(level) << "] "
                  << message << std::endl;
    }
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR:   return "ERROR";
        default:                return "UNKNOWN";
    }
}