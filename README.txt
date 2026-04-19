============================================================
PROJEKT: DevOpsBot AI - Inteligentny Asystent Systemowy
PRZEDMIOT: Języki Programowania Obiektowego 2025/2026
AUTOR: Mateusz Kołodziejczak, Maciej Kwiatkowski
============================================================

1. CEL PROJEKTU
Aplikacja wykorzystuje lokalne modele językowe (LLM) do automatyzacji
zarządzania procesami systemowymi. Program pozwala na komunikację
z modelem w języku naturalnym, który następnie generuje i automatycznie
wykonuje komendy systemowe (np. ping, sprawdzenie procesów).

2. FUNKCJONALNOŚCI
- Komunikacja z Ollama API (localhost:11434) bez dostępu do internetu.
- Definiowanie System Promptu (kontekst roli DevOps) oraz User Promptu.
- Interfejs graficzny (GUI) z podglądem generowanego kodu i wyniku komendy.
- Automatyczne wywoływanie komend systemowych po ich wygenerowaniu.
- Obsługa wielowątkowości (responsywne GUI podczas pracy modelu).

3. INSTRUKCJA URUCHOMIENIA 
a) Uruchom Ollama: 'ollama serve' oraz 'ollama run bielik'.
b) Sklonuj repozytorium: git clone [link-do-githuba].
c) Skonfiguruj projekt przez CMake: 
   cmake -B build
   cmake --build build
d) Uruchom aplikację: ./DevOpsBot

4. TESTY JEDNOSTKOWE
Aby uruchomić testy logiczne (CommandExecutor):
cd build
ctest --output-on-failure