# Compilador C++
CXX = g++

# Flags de compilação:
# -Isrc: Informa ao compilador para procurar arquivos de cabeçalho (.hpp) no diretório 'src'
# -std=c++17: Usa o padrão C++17
# -Wall: Mostra todos os avisos (warnings)
# -pthread: Essencial para linkar a biblioteca de threads
CXXFLAGS = -Isrc -std=c++17 -Wall -pthread

# Nome do executável final
TARGET = test_logger

# Diretórios
SRCDIR = src
OBJDIR = obj

# Encontra automaticamente todos os arquivos .cpp no diretório de fontes
SOURCES := $(wildcard $(SRCDIR)/*.cpp)

# Gera a lista de arquivos objeto (.o) correspondentes, colocando-os no diretório de objetos
OBJECTS := $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

# Regra principal: o que fazer quando 'make' é executado
all: $(TARGET)

# Regra para linkar os arquivos objeto e criar o executável
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Regra para compilar os arquivos .cpp (de src/) em .o (para obj/)
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(OBJDIR) # Cria o diretório de objetos, se não existir
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Regra para limpar os arquivos gerados
clean:
	rm -rf $(OBJDIR) $(TARGET) server_log.txt