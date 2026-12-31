# Weryfikacja 0.2.0

Testowano na źródłach wydania Tessera Screen Manager `screens-v0.4.140`, API pluginów 0.40, oraz ESPHome 2026.11.1, na profilu Guition ESP32-S3-4848S040 z identycznym przypisaniem pinów I2S jak w oryginalnym pluginie.

| Test | Wynik |
|---|---|
| Oficjalny `tools/check.py`, z manifestem wydania 0.4.140 i jego listą płytek | OK |
| `esphome config` na pełnym profilu Guition i pluginie | OK |
| `esphome compile --only-generate` | OK |
| Kontrola składni C++ kompilatorem Xtensa, nowy komponent i wygenerowany `main.cpp` | OK |
| Faktyczna kompilacja `guition_speaker.cpp` do pliku obiektowego | OK |
| Pełny build / link firmware | Niepotwierdzony; kompilacja komponentu OK, końcowe linkowanie nie zostało zakończone w chwili przygotowania paczki |
| Tłumaczenia EN/PL i format sygnału WAV | OK |
| Fizyczne urządzenie, ekran, reakcja na dotyk, jakość dźwięku, TTS | Nie testowano |

Oryginalny plugin 0.1.0 był odrzucany przez walidator za niedozwolone `substitutions:` w `plugin.yaml`. W 0.2.0 usunięto tę sekcję, zarezerwowano prefiks `ts_` wyłącznie dla deklarowanych funkcji, dodano prawdziwy komponent ESPHome i interfejs 2×2.

Profil testowy nie zawierał rzeczywistych danych Wi-Fi ani kluczy użytkownika. Do ZIP dołączono wyłącznie źródła pluginu, a nie firmware z konfiguracją testową. Nie oszacowano dokładnego przyrostu rozmiaru flash względem firmware bez pluginu.
