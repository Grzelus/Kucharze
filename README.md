# Symulacja Ucztujących Kucharzy (IPC System V)

Ten projekt to implementacja klasycznego problemu współbieżności (wariacja problemu Ucztujących Filozofów) w języku C, wykorzystująca mechanizmy komunikacji międzyprocesowej (IPC) z rodziny System V w środowisku Linux.

## 📝 Opis programu

Program symuluje grupę kucharzy, którzy naprzemiennie wykonują trzy czynności:
1. **Myślą** (symulacja pracy własnej).
2. **Są głodni** i próbują zdobyć sztućce (zasoby współdzielone), aby usiąść przy stole.
3. **Są przy stole**, gdzie podejmują decyzję czy ugotować potrawę (Producent) czy ją zjeść (Konsument), w zależności od stanu stołu.

Celem programu jest demonstracja synchronizacji procesów oraz bezpiecznego zarządzania zasobami współdzielonymi w celu uniknięcia zakleszczeń (deadlocks) i wyścigów (race conditions).

## 🛠️ Użyte technologie i mechanizmy

W projekcie wykorzystano standard **C11** oraz biblioteki systemowe Unix/Linux. Główne mechanizmy IPC użyte w kodzie to:

### 1. Semafory (Semaphores)
* Służą do synchronizacji dostępu do "widelców" (zasobów krytycznych).
* Każdy kucharz potrzebuje dwóch widelców, aby usiąść do stołu.
* Dodatkowy semafor (binarny) może pełnić rolę "kelnera" lub ogranicznika liczby osób przy stole, aby zapobiec zakleszczeniom.

### 2. Kolejki komunikatów (Message Queues)
* Reprezentują fizyczną przestrzeń na stole.
* Pojedynczy komunikat w kolejce to "porcja jedzenia" o określonej wadze.
* Kucharze wysyłają komunikaty (`msgsnd` - gotowanie) lub je odbierają (`msgrcv` - jedzenie).

### 3. Pamięć współdzielona (Shared Memory)
* Przechowuje globalną zmienną `aktualna_waga_stolu`.
* Pozwala wszystkim procesom (kucharzom) na bieżąco monitorować całkowite obciążenie stołu, co wpływa na decyzję o gotowaniu (nie można przekroczyć dopuszczalnego obciążenia).

### 4. Procesy (Fork)
* Funkcja `fork()` tworzy osobne procesy dla każdego kucharza, co pozwala na ich równoległe (współbieżne) działanie.

## 🚀 Instrukcja uruchomienia

Aby skompilować i uruchomić projekt, użyj załączonego pliku `Makefile`:

```bash
# Kompilacja
make kucharze

# Uruchomienie
./kucharze

# Czyszczenie (opcjonalnie)
make clean

## 🤖 Wykorzystanie Sztucznej Inteligencji (AI)

W procesie tworzenia i debugowania tego projektu wykorzystano asystenta AI jako wsparcie techniczne. Zakres współpracy obejmował:

1.  **Analiza i naprawa błędów kompilacji:**
    * Rozwiązanie problemu braku kompatybilności funkcji `usleep` ze standardem C11 poprzez dodanie flagi `_DEFAULT_SOURCE`.
    * Korekta użycia nieistniejącej funkcji `ppid()` na poprawną funkcję systemową `getpid()` w celu zapewnienia unikalności procesów potomnych.
    * Poprawa flagi `NOWAIT` na `IPC_NOWAIT` w funkcjach odbierających komunikaty.

2.  **Zrozumienie mechanizmów IPC:**
    * Wyjaśnienie działania funkcji `msgctl` z flagą `IPC_RMID` w kontekście czyszczenia "martwych" kolejek komunikatów po poprzednich uruchomieniach programu.
    * Analiza logiki synchronizacji między procesami (kucharzami) a zasobami (stołem i widelcami).

3.  **Refaktoryzacja kodu:**
    * Dostosowanie nagłówków bibliotek do wymagań kompilatora GCC z flagami `-Wall -Wextra -pedantic`.