# Compilador C++
CXX = g++

# Flags de compilação
CXXFLAGS = -Isrc -std=c++17 -Wall -pthread

# Diretórios
SRCDIR = src
OBJDIR = obj

# --- Configuração do Servidor ---
SERVER_TARGET = chat_server
SERVER_MAIN = $(SRCDIR)/server_main.cpp
SERVER_SOURCES := $(wildcard $(SRCDIR)/Server.cpp $(SRCDIR)/ClientHandler.cpp $(SRCDIR)/ChatRoom.cpp $(SRCDIR)/Logger.cpp)
SERVER_OBJS := $(SERVER_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o) $(OBJDIR)/server_main.o

# --- Configuração do Cliente ---
CLIENT_TARGET = chat_client
CLIENT_MAIN = $(SRCDIR)/client_main.cpp
CLIENT_OBJS := $(OBJDIR)/client_main.o

# Regra principal: 'make all' compila ambos
all: $(SERVER_TARGET) $(CLIENT_TARGET)

# Regra para compilar o servidor
$(SERVER_TARGET): $(SERVER_OBJS)
	$(CXX) $(CXXFLAGS) -o $(SERVER_TARGET) $(SERVER_OBJS)

# Regra para compilar o cliente
$(CLIENT_TARGET): $(CLIENT_OBJS)
	$(CXX) $(CXXFLAGS) -o $(CLIENT_TARGET) $(CLIENT_OBJS)

# Regra genérica para compilar qualquer .cpp de src/ para obj/
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Regra para limpar os arquivos gerados
clean:
	rm -rf $(OBJDIR) $(SERVER_TARGET) $(CLIENT_TARGET) server_log.txt