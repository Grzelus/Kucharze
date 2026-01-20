# Kucharze - Linux IPC Program

Program symulujący problem filozofów (kucharzy) używający System V IPC (semafory, kolejki komunikatów, pamięć dzielona).

## Wymagania

- Linux (Ubuntu) lub WSL na Windows
- GCC compiler
- Biblioteki systemowe Linux (sys/sem.h, sys/msg.h, sys/shm.h)

## Kompilacja na Linux

```bash
make
```

Lub ręcznie:
```bash
gcc -Wall -Wextra -std=c11 -pedantic -o kucharze main.c
```

## Uruchomienie

```bash
./kucharze
```

Zatrzymanie: `Ctrl+C`

## Rozwijanie na Windows dla Linux

### Opcja 1: WSL (Windows Subsystem for Linux) - **ZALECANE**

1. **Zainstaluj WSL:**
   ```powershell
   wsl --install
   ```
   Lub w PowerShell jako administrator:
   ```powershell
   wsl --install -d Ubuntu
   ```

2. **Uruchom Ubuntu:**
   ```powershell
   wsl
   ```

3. **Zainstaluj narzędzia deweloperskie:**
   ```bash
   sudo apt update
   sudo apt install build-essential
   ```

4. **Przejdź do projektu:**
   ```bash
   cd /mnt/c/Users/ninia/Repos/Kucharze
   ```

5. **Kompiluj i uruchamiaj:**
   ```bash
   make
   ./kucharze
   ```

**Zalety WSL:**
- Pełna kompatybilność z Linux
- Dostęp do plików Windows przez `/mnt/c/`
- Możliwość użycia VS Code z rozszerzeniem WSL
- Wszystkie narzędzia Linux działają natywnie

### Opcja 2: Docker

1. **Zainstaluj Docker Desktop dla Windows**

2. **Utwórz Dockerfile:**
   ```dockerfile
   FROM ubuntu:latest
   RUN apt-get update && apt-get install -y build-essential
   WORKDIR /app
   COPY . .
   CMD ["bash"]
   ```

3. **Uruchom kontener:**
   ```bash
   docker build -t kucharze-dev .
   docker run -it -v ${PWD}:/app kucharze-dev
   ```

### Opcja 3: Maszyna wirtualna

- Zainstaluj VirtualBox lub VMware
- Zainstaluj Ubuntu jako VM
- Udostępnij folder projektu

### Opcja 4: Remote Linux Server

- SSH do serwera Linux
- SCP pliki projektu
- Kompiluj i testuj zdalnie

## Uwagi

- Program używa System V IPC, które są dostępne tylko na Linux/Unix
- Nie można skompilować ani uruchomić natywnie na Windows
- WSL jest najprostszą opcją dla deweloperów Windows

## Rozwiązywanie problemów

**Błąd kompilacji: "kucharze.h: No such file":**
- Zmień `#include "kucharze.h"` na `#include "main.h"` w main.c
- Lub zmień nazwę pliku `main.h` na `kucharze.h`

**Błąd: "Permission denied" przy uruchomieniu:**
```bash
chmod +x kucharze
```

**Błąd IPC: "Resource temporarily unavailable":**
- Sprawdź czy poprzednie instancje nie pozostawiły zasobów IPC:
```bash
ipcs -a  # Wyświetl wszystkie IPC
ipcrm -a # Usuń wszystkie IPC (ostrożnie!)
```
