# Port Scanner em C (v1)

Primeira versão de um port scanner escrito em C. Nesta etapa, ele testa **uma única porta de um único IP por execução**, e o alvo é definido manualmente no código.

O objetivo é entender a base de uma conexão TCP com a API de sockets antes de automatizar a varredura.

## Como funciona

1. `getaddrinfo()` converte o IP e a porta (strings) na estrutura de endereço usada pelos sockets. Com `AF_UNSPEC`, aceita IPv4 ou IPv6, e `SOCK_STREAM` indica TCP.
2. `socket()` cria o socket com os dados retornados.
3. `connect()` tenta estabelecer a conexão TCP (*TCP connect scan*).
4. O resultado é impresso: sucesso significa que a porta está aberta. Em caso de falha, `strerror(errno)` mostra o motivo.
5. `freeaddrinfo()` e `close()` liberam os recursos.

## Requisitos

- Linux, macOS ou WSL (usa a API de sockets POSIX)
- GCC ou Clang

Cabeçalhos necessários:

```c
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
```

## Configuração do alvo

Altere o IP e a porta na chamada de `getaddrinfo()`:

```c
int status = getaddrinfo("178.33.250.62", "80", &hints, &res);
```

## Compilação e execução

Considerando que o código está em `main.c`:

```bash
gcc -Wall -Wextra main.c -o portscanner
./portscanner
```

## Exemplos de saída

Porta aberta:

```
status: 0
fd: 3
SUCESSO ! - 0
```

Porta fechada:

```
status: 0
fd: 3
-1, Connection refused
```

| Resultado | Interpretação provável |
|---|---|
| `SUCESSO` | Porta aberta |
| `Connection refused` | Porta fechada (ou firewall rejeitando) |
| `Connection timed out` | Porta filtrada ou host sem resposta |

## Limitações da v1

- IP e porta fixos no código.
- Uma porta por execução.
- Sem timeout próprio: em portas filtradas, o `connect()` pode demorar bastante.
- Os retornos de `getaddrinfo()` e `socket()` não são validados. Se `getaddrinfo()` falhar, o programa acessa um ponteiro inválido.
- A variável `ipstr` é declarada, mas ainda não é usada.

## Próximos passos



## Aviso

Use apenas em máquinas suas ou com autorização explícita. Para testes, o projeto Nmap disponibiliza o host `scanme.nmap.org`.