# Lab 01 — Reconhecimento com Nmap

> ⚠️ Todos os testes foram feitos em ambiente local, contra um container
> criado por mim. Não escaneie sistemas sem autorização.

## Objetivo
Usar o Nmap para descobrir portas, serviços e versões de um alvo, entender
o que um atacante conclui dessas informações e como o scan aparece nos logs
de quem defende.

## Ambiente
| Item | Valor |
|---|---|
| Atacante | Arch Linux (host), Nmap 7.993 |
| Alvo | Container Docker com DVWA (Apache 2.4.25 / Debian) |
| Rede | Bridge padrão do Docker (172.17.0.0/16), alvo publicado em 127.0.0.1:80 |
| Data | 29/12/2026 |

Subindo o alvo:
```bash
docker run -d --name alvo -p 127.0.0.1:80:80 vulnerables/web-dvwa
```

## Passo a passo

### 1. Descoberta de portas e serviços
```bash
nmap -sV -p- 127.0.0.1
```
| Flag | Função |
|---|---|
| `-sV` | Detecta serviço e versão em cada porta aberta |
| `-p-` | Varre as 65535 portas (o padrão só varre as 1000 mais comuns) |

![scan completo](cyberLabs/01-nmap-recon/evidences/nmap-sV.png)

**Resultado:** 14 portas abertas e 65521 fechadas (`conn-refused`).
Como o scan foi no `127.0.0.1`, ele inclui serviços do meu próprio host
(Steam Remote Play na 27036, servidor web do CLion na 63342, um servidor Go
na 39403). O alvo do lab é a porta **80/tcp: Apache httpd 2.4.25 (Debian)**.

> Observação: serviços com `?` (ex.: `ndmps?`, `pago-services1?`) são
> palpites do Nmap baseados só no número da porta, não confirmações.

### 2. Verificação de uma porta específica
```bash
nmap -sC -sV -p 8080 127.0.0.1
```
![porta 8080 fechada](cyberLabs/01-nmap-recon/evidences/nmap-sV-port.png)

**Resultado:** `8080/tcp closed`. Não há nada escutando ali, porque o container
foi publicado na 80. Ficou como lição: **confirmar o mapeamento de portas
(`docker ps`) antes de escanear**.

### 3. Scripts padrão no alvo correto
```bash
nmap -sC -sV -p 80 127.0.0.1
```
`-sC` roda os scripts NSE padrão (título da página, métodos HTTP, cabeçalhos...).

[ colar aqui a print e a saída deste scan ]

## Análise do resultado
- **Versão exposta:** `Apache 2.4.25` é de 2016. Próximo passo de um atacante:
  pesquisar essa versão no [NVD](https://nvd.nist.gov/) e no `searchsploit`.
  Cuidado: distribuições como o Debian aplicam correções sem mudar o número
  da versão, então a versão sozinha **não prova** que há vulnerabilidade.
  É um ponto de partida para validação.
- **Superfície de ataque:** o host tem 14 portas abertas, e boa parte delas
  é de aplicativos de desktop. Em um servidor real, cada porta aberta
  desnecessária é risco.

## Visão do defensor: o scan nos logs
Logs do Apache do container (`/var/log/apache2/access.log`):

![log do apache](cyberLabs/01-nmap-recon/evidences/log-dvwa.png)

| Evidência no log | Interpretação |
|---|---|
| `GET / HTTP/1.0` às 13:21:20 (UTC) | Sondagem do `-sV`, que bate com o scan 1 (10:21 -0300) |
| User-Agent `Mozilla/5.0 (compatible; Nmap Scripting Engine; ...)` | Os scripts NSE se identificam por padrão, o que facilita detectar |
| `GET /nmaplowercheck1798550631` → 404 | O Nmap testa como o servidor responde a páginas inexistentes (o número é o timestamp do scan) |
| `GET /HNAP1`, `GET /evox/about`, `POST /sdk` → 404 | Sondas de identificação de dispositivos e serviços; 404 significa que não existem aqui |
| Origem `172.17.0.1` | É o gateway da bridge do Docker. O tráfego do host chega ao container com esse IP |

## Como se defender / detectar
- Alertar no log para requisições com `Nmap Scripting Engine` no User-Agent
  (ex.: `grep "Nmap Scripting Engine" access.log`). O atacante pode trocar o
  User-Agent, então isso **detecta o scan preguiçoso**, não todos.
- Muitos 404 em sequência vindos do mesmo IP indicam enumeração.
- Reduzir a exposição de versão: `ServerTokens Prod` e `ServerSignature Off`
  no Apache.
- Firewall: abrir só as portas necessárias.
- Em produção, usar IDS (Suricata/Snort) e rate limiting.

## Referências
- Nmap Reference Guide — https://nmap.org/book/man.html
- Documentação do NSE — https://nmap.org/book/nse.html
