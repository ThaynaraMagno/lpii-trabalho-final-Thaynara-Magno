#!/bin/bash

echo "--- Iniciando Teste Automatizado do Chat ---"

# Limpar log antigo
rm -f server_log.txt

# Iniciar o servidor em segundo plano
./chat_server 8080 &
SERVER_PID=$!
echo "Servidor iniciado com PID: $SERVER_PID"

# Esperar até que a porta 8080 esteja a ser utilizada, com um tempo limite de 5 segundos
echo "A aguardar que o servidor esteja pronto..."
timeout 5 bash -c 'until lsof -i :8080 -sTCP:LISTEN -t >/dev/null; do sleep 0.5; done'

# Verificar se o servidor iniciou com sucesso
if [ $? -ne 0 ]; then
    echo "ERRO: O servidor não iniciou na porta 8080 a tempo."
    echo "A terminar o teste."
    kill $SERVER_PID
    exit 1
fi
echo "Servidor está pronto e a escutar."

# Função para simular um cliente
run_client() {
  local name=$1
  local messages=$2
  # Redireciona a saída de erro do cliente para a saída padrão para a podermos ver
  coproc CLIENT_PROC (./chat_client 127.0.0.1 8080 "$name" > /dev/null 2>&1)
  
  echo -e "$messages" >&${CLIENT_PROC[1]}
  echo "Cliente '$name' iniciado e a enviar mensagens."
}

# Simular Clientes
run_client "Alice" "Olá a todos!\n"
sleep 0.5 # Pequena pausa para garantir que os clientes não se liguem exatamente ao mesmo tempo
run_client "Bruno" "Olá Alice! Tudo bem?\n"

echo "A simulação está a decorrer por 5 segundos..."
sleep 5

# Parar os processos de forma segura
echo "A terminar o teste..."
# O '|| true' evita mensagens de erro se os processos já tiverem terminado
pkill chat_client || true 
kill $SERVER_PID

echo "--- Teste Concluído ---"
echo "Verifique o ficheiro 'server_log.txt' para ver o registo completo da atividade."