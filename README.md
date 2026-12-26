# Pöly 0.1

Pölypilvi. Jokaisella koskettimella on oma lyhyt hiukkasääni ja hitaampi pilvi.
Cohesion vetää törmäysten säveliä materiaalin määräämään osasävelsarjaan.
Mass kasvattaa raekestoa, Charge lisää tapahtumia ja Collisions nostaa ne esiin.
Cloud ja Space säätävät jatkuvaa pohjaa ja tilaa.

Material vaihtaa kuutta piirrettä. Tiheys, vaimeneminen, spektrin venytys,
pilven taso, kohinaimpulssit ja huojunta vaihtuvat pehmeästi. Soinnit ovat kuvitteellisia.

| Numero | Material | Luonne |
|---|---|---|
| 0 | House dust | Pehmeä huonepöly |
| 1 | Asbestos | Pitkät säikeiset sivuäänet |
| 2 | Radioactive | Lyhyet mittarin napsahdukset |
| 3 | Sand | Tiheä hiekkasade |
| 4 | Pollen | Hitaasti huojuva siitepöly |
| 5 | Metal | Epäharmoninen kilinä |
| 6 | Ash | Matala rahina |
| 7 | Stardust | Korkea, pitkään soiva tähtipöly |

Viimeinen renderöintiargumentti on materiaalin numero 0–7.
Metallipölyn vertailuasetus on 0.83 0.77 0.45 0.58 0.68 0.76 0.81 5.

16-ääninen stereo, velocity ja pitch bend ±2 puolisävelaskelta. Kaikki äänet syntyvät synteesillä.
Ympäristön kello käy myös koskettimien ollessa vapaina. Bloom säätää nousua ja jälkisointia.

Säätimet järjestyksessä (liukusäätimet 0–1)

Cloud, Cohesion, Mass, Charge, Bloom, Collisions, Space, Material

## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Poly_artefacts/Release-kansiosta.
Ensiversiossa on JUCE-vakioeditori. Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 33 sekuntia ja jättää 12 sekuntia hännälle.
Valinnaiset argumentit ovat säätimien järjestyksessä.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3

Testi tarkistaa hiljaisuuden, äänten kierrätyksen, lähtötason ja lyhyen hännän kolmella näytetaajuudella.

    g++ -O3 -std=c++20 test.cpp -o test-engine
    ./test-engine
