# Third-party notices

T.I.T.A.N. itself is GPL-3.0-or-later. It bundles or downloads the components below under their own licences. Licence texts of the Python packages are in `runtime/Lib/site-packages/<package>.dist-info`, Python's in `runtime/LICENSE.txt`, three.js in `web/vendor/three/LICENSE`; the Barlow fonts are under the SIL OFL 1.1 (https://openfontlicense.org).

## Bundled in the Windows zip

| Component | Licence |
| --- | --- |
| Python 3.13 (embeddable runtime) | PSF License |
| piper-tts 1.9.1 (voice engine, includes espeak-ng data and a g2pW component) | **GPL-3.0-or-later**; g2pW Apache-2.0; espeak-ng GPL-3.0 |
| onnxruntime | MIT |
| vosk 0.3.41 (speech recognition engine) | Apache-2.0 (ships libgcc / libstdc++ DLLs under GPL with runtime exception) |
| pywebview 6.2.1, pythonnet 3.2.1, clr_loader | BSD-3-Clause, MIT, MIT |
| aiohttp, aiosignal, frozenlist, multidict, yarl, propcache, grpcio, opentelemetry-api, requests, anthropic, flatbuffers | Apache-2.0 (aiohttp also MIT) |
| numpy, scipy, protobuf, httpx2, httpcore2, idna, h11 | BSD-3-Clause / BSD-style (h11 MIT) |
| pillow | MIT-CMU (HPND) |
| cryptography | Apache-2.0 or BSD-3-Clause |
| certifi, tqdm, pyttsx3 | MPL-2.0 (tqdm MPL-2.0 AND MIT) |
| pywin32, aiohappyeyeballs, typing_extensions | PSF |
| comtypes, mss, keyboard, sounddevice, pathvalidate, pydantic, pydantic_core, anyio, attrs, urllib3, truststore, bottle, charset_normalizer, cffi (MIT-0), docstring_parser, jiter, annotated_types, typing_inspection, packaging, sniffio, pip | MIT / Apache-2.0 / BSD |
| three.js (web/vendor/three) | MIT |
| Barlow and Barlow Condensed fonts (Jeremy Tribby) | SIL Open Font License 1.1 |

- **Shop locations and prices** (`flighthelper/web_obtain.json`): community-submitted data from **UEX Corp** (uexcorp.space, API 2.0), snapshot dated in the file; item ids matched to game class names with the id table of StarCitizenWiki/scunpacked-data (only ids used). Credit: UEX Corp and its contributors. Prices change with patches.

## Downloaded by the app at runtime (not shipped)

- **Piper English voice `en_US-ryan-medium`** (rhasspy/piper-voices): the model is MIT, but the voice was trained on the RyanSpeech dataset, licensed **CC BY-NC-SA 4.0 (non-commercial)**. Use T.I.T.A.N. non-commercially.
- **Piper Italian voice "Ugo" `it_IT-ugo-medium`** by Einrich99 (huggingface.co/Einrich99/PiperTTS-UGO-Italian): **CC BY 4.0**. Credit: Einrich99.
- **Vosk speech models** (alphacephei.com/vosk/models): Apache-2.0.
- **StarBreaker** (github.com/diogotr7/starbreaker): downloaded only when you build the Blueprints catalog from your own game files; see its repository for its licence.
- **D-BOX connector** (`motioncore`, d-box.com): downloaded by *TITAN Motion Setup* from D-BOX; proprietary, subject to D-BOX's terms. Not redistributed here.
- Anthropic API: only used with your own API key.

## Trademarks

Star Citizen, Roberts Space Industries and related names are trademarks of Cloud Imperium Games. This is an unofficial fan project.
