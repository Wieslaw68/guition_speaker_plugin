# Głośnik Guition

Plugin dla Tessera Screen Manager 0.4.140 (API 0.40) na Guition ESP32-S3-4848S040. Obsługuje głośnik NS4168, audio mono I2S, odtwarzacz Home Assistant, TTS, głośność, wyciszenie i test dźwięku. Nie konfiguruje mikrofonu. Kafelek steruje lokalnie, również bez połączenia z Home Assistant.

## Instalacja

1. Upewnij się, że płytka ma wzmacniacz NS4168 i zwory ustawione dla głośnika. Nie łącz z pluginem `guition_relays` ani konfiguracją przekaźników na tych samych liniach: BCLK GPIO1, LRCLK GPIO2, DOUT GPIO40.
2. Zastąp pliki starego pluginu w jego repozytorium lub folderze (identyfikator nadal `guition_speaker`). Przy instalacji z folderu: `/config/tessera-plugins/guition_speaker/` musi zawierać bezpośrednio `tessera-plugin.yaml`. Zaktualizuj plugin i skompiluj firmware ekranu. Poczekaj na ponowne połączenie.
3. W edytorze układu Tessera wybierz kafelek **Głośnik** w grupie pluginów, umieść go w wolnym obszarze 2×2, zapisz i wyślij układ. Sterowanie jest też w Ustawienia → Pluginy → Głośnik Guition.
4. Sprawdź encję `Media Player` w Home Assistant i przetestuj TTS. Test dźwięku wysyła krótki, cichy sygnał z aktualną głośnością, tylko gdy odtwarzacz nie odtwarza dźwięku. Nie zmienia wyciszenia. Komunikat o wysłaniu sygnału nie oznacza potwierdzenia fizycznego odtwarzania.

## Uwagi

Piny oraz parametry 48 kHz/16 bit/mono zostały zachowane. Przybliżony koszt flash jest tylko szacunkiem. Fizyczna płytka, dźwięk i TTS wymagają próby. Przed publikacją w katalogu społeczności zmień `maintainer: local` na nazwę swojego konta GitHub.
