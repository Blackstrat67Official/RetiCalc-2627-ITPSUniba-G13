# Esonero Reti di Calcolatori a.a. 2026-27 - II Assegnazione (Socket UDP e DNS)

- **Gruppo:** G13
- **Componenti:**
  - Palmieri Davide (865810)
  - Lusha Endri (865525)
- **Sistema Operativo utilizzato:** Windows 11 (MinGW-w64 GCC)
- **Ambiente di sviluppo:** Eclipse IDE for C/C++ Developers / Visual Studio Code

## Architettura dei progetti
- `serverUDP_G13/src/`:
  - `protocol.h` / `protocol.c`: livello di astrazione portabile Windows/POSIX, risoluzione DNS diretta e inversa (`gethostbyname` / `gethostbyaddr`) e primitive UDP.
  - `server.c`: server UDP in ascolto permanente (porta di default `5193` o passata da riga di comando) che effettua lookup DNS inverso del client, conferma con `OK` e converte in maiuscolo le vocali delle stringhe ricevute.
- `clientUDP_G13/src/`:
  - `protocol.h` / `protocol.c`: modulo condiviso di rete e risoluzione DNS.
  - `client.c`: client UDP che risolve l'hostname del server, invia il messaggio iniziale, trasmette stringhe alfanumeriche fino all'inserimento di una riga vuota e stampa le vocali maiuscole ricevute.

## Compilazione da terminale (Windows MinGW)
```bash
gcc serverUDP_G13/src/server.c serverUDP_G13/src/protocol.c -o serverUDP.exe -lws2_32
gcc clientUDP_G13/src/client.c clientUDP_G13/src/protocol.c -o clientUDP.exe -lws2_32
```
