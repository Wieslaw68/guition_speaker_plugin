# Guition Speaker

Hardware audio and a local speaker tile for Tessera Screen Manager 0.4.140 (plugin API 0.40), Guition ESP32-S3-4848S040. It provides mono I2S (NS4168) and the Home Assistant `Media Player` entity with announcement/TTS and media pipelines. No microphone. Local controls also work without Home Assistant connectivity.

## Set up

1. Check that the Guition board has the NS4168 speaker hardware and its jumpers are set to audio, not relays. Do not install `guition_relays` or any override that uses the same pins: BCLK GPIO1, LRCLK GPIO2, DOUT GPIO40.
2. Replace the old plugin files in the same folder/repository (keep the ID `guition_speaker`), then update it in Tessera. If using a local folder, use `/config/tessera-plugins/guition_speaker/` containing `tessera-plugin.yaml` directly. Update the display firmware and wait for it to reconnect.
3. Open Layout, add the **Speaker** tile from Plugins (2×2), and save/send the layout. Alternatively, open Settings → Plugins → Guition Speaker to change volume, mute or play a quiet test tone.
4. Check the `Media Player` entity in Home Assistant and test a TTS announcement. The test only plays while idle or paused, at the selected volume (does not unmute). A sent tone is not proof of working speakers.

## Hardware and limitations

The original I2S pins and 48 kHz / 16-bit mono stream are retained, with a separate announcement and music input. Firmware API and manifest target the 0.4.140 release. Physical speaker, wiring, actual audio levels and playback on the board need a hardware test. `flash_kb` is an estimate. `maintainer: local` is for a private plugin; set your GitHub account before publishing it in the community index.
