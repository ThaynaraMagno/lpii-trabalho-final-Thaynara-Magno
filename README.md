
# **Servidor de Chat Multiusuário em C++**

Este repositório contém o trabalho final da disciplina de **Programação Concorrente (LPII)**. O projeto consiste num sistema de chat cliente/servidor desenvolvido em C++, com foco na implementação correta de conceitos de concorrência, comunicação em rede e robustez do sistema.


## 📋 Funcionalidades Implementadas

O sistema suporta todas as funcionalidades obrigatórias e várias funcionalidades opcionais avançadas:

  * **Servidor TCP Concorrente:** Capaz de gerir múltiplas ligações de clientes simultaneamente.
  * **Arquitetura Multithread:** Cada cliente ligado é gerido por uma thread dedicada, garantindo que a thread principal do servidor permaneça responsiva para aceitar novas ligações.
  * **Comunicação em Tempo Real:** As mensagens enviadas por um cliente são retransmitidas (broadcast) para todos os outros participantes na sala de chat.
  * **Biblioteca de Log Thread-Safe (`libtslog`):** Todas as ações importantes do servidor (ligações, desconexões, erros) são registadas num ficheiro `server_log.txt` de forma segura e sincronizada.
  * **Histórico de Mensagens:** Novos utilizadores recebem as últimas 10 mensagens do chat ao ligarem-se, permitindo-lhes contextualizar-se na conversa.
  * **Sistema de Comandos:**
      * `/list`: Exibe uma lista de todos os utilizadores atualmente online.
      * `/w <utilizador> <mensagem>` ou `/whisper <utilizador> <mensagem>`: Envia uma mensagem privada para um utilizador específico.
  * **Encerramento Gracioso (Graceful Shutdown):** O servidor captura o sinal de interrupção (`Ctrl+C`) para se desligar de forma limpa, garantindo que todas as threads de clientes terminem a sua execução e que todos os recursos (como sockets e ficheiros) sejam libertados corretamente.


## 🛠️ Como Compilar e Executar

### Pré-requisitos

  * Um compilador C++ moderno (g++)
  * Utilitário `make`
  * Sistema operativo baseado em Unix (Linux, macOS)

### 1\. Compilação

Para compilar o servidor e o cliente, navegue até à pasta raiz do projeto e execute o comando `make`:

```bash
make
```

Este comando irá gerar dois executáveis na pasta raiz: `chat_server` e `chat_client`. Para limpar os ficheiros compilados, pode usar `make clean`.

### 2\. Execução Manual

É necessário abrir pelo menos dois terminais (um para o servidor e um para cada cliente).

#### Iniciar o Servidor

No primeiro terminal, inicie o servidor, especificando a porta que ele deve escutar (ex: 8080).

```bash
./chat_server 8080
```

O servidor ficará ativo. Para o desligar de forma segura, prima `Ctrl+C`.

#### Ligar um Cliente

Em outros terminais, inicie os clientes, fornecendo o endereço IP do servidor (`127.0.0.1` para local), a porta e um nome de utilizador.

```bash
# Ligar o primeiro cliente
./chat_client 127.0.0.1 8080 Alice

# Ligar o segundo cliente (noutro terminal)
./chat_client 127.0.0.1 8080 Bruno
```

### 3\. Teste Automatizado

Um script de teste (`test_chat.sh`) está incluído para simular a interação de múltiplos clientes e verificar a funcionalidade básica.

```bash
# Primeiro, dê permissão de execução (apenas uma vez)
chmod +x test_chat.sh

# Execute o script
./test_chat.sh
```



## 🏗️ Estrutura do Projeto

```
.
├── Makefile             # Regras de compilação para o projeto
├── README.md            # Este ficheiro de documentação
├── chat_server          # Executável do servidor (gerado via make)
├── chat_client          # Executável do cliente (gerado via make)
├── server_log.txt       # Ficheiro de log (gerado em tempo de execução)
├── test_chat.sh         # Script de teste automatizado
├── docs/                # Contém documentação adicional, como diagramas
└── src/                 # Contém todo o código fonte
    ├── Logger.hpp/.cpp
    ├── Server.hpp/.cpp
    ├── ChatRoom.hpp/.cpp
    ├── ClientHandler.hpp/.cpp
    ├── server_main.cpp  # Ponto de entrada (main) do servidor
    └── client_main.cpp  # Ponto de entrada (main) do cliente
```