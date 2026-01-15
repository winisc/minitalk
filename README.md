# Minitalk

## 📚 Descrição

**Minitalk** é um projeto de comunicação entre processos usando sinais do sistema Unix. O projeto consiste em um programa cliente e um servidor que se comunicam exclusivamente através de sinais `SIGUSR1` e `SIGUSR2`, implementando um protocolo de comunicação binária.

## 🎯 Objetivos

- Implementar comunicação entre processos usando sinais Unix
- Criar um protocolo de comunicação binária usando apenas dois sinais
- Entender o funcionamento de sinais e handlers de sinais
- Gerenciar comunicação síncrona entre cliente e servidor

## 🔧 Funcionalidades

### Servidor (`server`)
- Recebe o PID do processo servidor
- Aguarda mensagens de clientes
- Decodifica sinais recebidos em caracteres
- Exibe mensagens recebidas

### Cliente (`client`)
- Recebe PID do servidor e uma string como argumentos
- Envia a string para o servidor usando sinais
- Converte cada caractere em sequência de bits
- Envia cada bit usando `SIGUSR1` (0) ou `SIGUSR2` (1)

### Versão Bonus
- Confirmação de recebimento de mensagens
- Suporte para strings Unicode
- Melhor tratamento de erros

## 📦 Estrutura do Projeto

```
minitalk/
├── src/
│   ├── server.c           # Servidor (versão mandatória)
│   ├── client.c           # Cliente (versão mandatória)
│   ├── server_bonus.c     # Servidor (versão bonus)
│   └── client_bonus.c     # Cliente (versão bonus)
├── includes/              # Headers
├── libs/
│   ├── libft/            # Biblioteca libft
│   └── ft_printf/        # Biblioteca ft_printf
└── Makefile
```

## 🛠️ Compilação

```bash
make        # Compila versão mandatória (server e client)
make bonus  # Compila versão bonus (server_bonus e client_bonus)
make clean  # Remove arquivos objeto
make fclean # Remove executáveis e objetos
make re     # Recompila tudo
```

## 📖 Uso

### 1. Iniciar o servidor

Em um terminal, execute o servidor:

```bash
./server
```

O servidor exibirá seu PID:
```
PID: 12345
```

### 2. Enviar mensagem do cliente

Em outro terminal, execute o cliente com o PID do servidor e a mensagem:

```bash
./client 12345 "Hello, World!"
```

### 3. Ver resultado

O servidor exibirá a mensagem recebida:
```
Hello, World!
```

## 🔍 Como Funciona

### Protocolo de Comunicação

1. **Codificação**: Cada caractere é convertido em 8 bits (ASCII)
2. **Envio**: Cada bit é enviado como:
   - `SIGUSR1` = bit 0
   - `SIGUSR2` = bit 1
3. **Decodificação**: O servidor recebe os bits e reconstrói o caractere
4. **Sincronização**: O cliente aguarda confirmação antes de enviar o próximo bit

### Exemplo de Transmissão

Para enviar o caractere 'A' (ASCII 65 = 01000001):
```
Bit 0: SIGUSR1 (0)
Bit 1: SIGUSR1 (0)
Bit 2: SIGUSR2 (1)
Bit 3: SIGUSR1 (0)
Bit 4: SIGUSR1 (0)
Bit 5: SIGUSR1 (0)
Bit 6: SIGUSR1 (0)
Bit 7: SIGUSR1 (0)
```

## 💡 Exemplos de Uso

```bash
# Mensagem simples
./client 12345 "Hello"

# Mensagem com espaços (use aspas)
./client 12345 "Hello World"

# Mensagem longa
./client 12345 "Esta é uma mensagem de teste para o minitalk!"

# Múltiplas mensagens (execute o cliente várias vezes)
./client 12345 "Primeira"
./client 12345 "Segunda"
./client 12345 "Terceira"
```

## 🔧 Características Técnicas

- **Sinais usados**: `SIGUSR1` e `SIGUSR2`
- **Protocolo**: Bit a bit, LSB primeiro ou MSB primeiro
- **Sincronização**: Usando `pause()` e `kill()`
- **Robustez**: Tratamento de erros e validação de argumentos

## 📝 Notas Importantes

- O servidor deve ser executado primeiro para obter o PID
- O cliente precisa do PID exato do servidor
- Apenas um cliente pode enviar por vez (sem versão bonus)
- Sinais podem ser perdidos em sistemas muito carregados
- Use `kill -9 <PID>` para encerrar o servidor

## 🐛 Troubleshooting

**Problema**: Cliente não consegue enviar mensagem
- Verifique se o PID está correto
- Certifique-se de que o servidor está rodando
- Verifique permissões de processo

**Problema**: Mensagem recebida incorreta
- Pode ser problema de sincronização
- Tente enviar mensagens menores primeiro

## 🏫 42 School

Este projeto é parte do currículo da 42 School e testa conhecimentos em:
- Sinais Unix (signal handling)
- Comunicação entre processos (IPC)
- Programação de baixo nível
- Protocolos de comunicação
