# Pöly 0.3.1

DAW:n valmistajaluettelossa plugin löytyy nimellä **Attic Workshop**. Aiempi asetustunnus säilyy.

16-ääninen stereoambientsoitin. Valitse editorin yläreunasta Particles, Pölymöly tai Classic.
Painikkeet lataavat koko asetuksen. Particles-säätimellä voit sekoittaa kahta moottoria
muita asetuksia muuttamatta. Pitch bend on ±2 puolisävelaskelta.

## Pölymöly

Hiekkapölymyrsky. Suuri varaus synnyttää tiheästi törmäyksiä. Turbulenssi heiluttaa pilveä
ja heikohko koheesio päästää resonanssit huojumaan. Jos sävel katoaa rahinaan, nosta
Cohesion- ja Tonality-arvoja. Lisää liikettä nostamalla Charge tai vähennä kirkkautta
laskemalla Hardness-arvoa.

## Mistä sävel syntyy

Particles-asennossa jokainen nuotti virittää kolme vaimenevaa resonanssia.
Niitä herättävät suodatettu kohina ja lyhyet satunnaiset törmäykset. Nuotin vapautus
hajottaa sävelkeskusta, leventää resonansseja ja tuo esiin materiaalin kohinaa.
Classic käyttää version 0.1 oskillaattoreita ja rakeita. Kaikki äänet syntyvät reaaliajassa.

- Cloud ja Collisions säätävät jatkuvaa virtausta ja yksittäisiä osumia.
- Cohesion rajaa sävelten vaeltelua ja Tonality kaventaa resonansseja.
- Mass pidentää törmäysääniä. Charge lisää niiden määrää.
- Size vaikuttaa rakeiden tiheyteen, kestoon ja väriin. Hardness korostaa teräviä osumia.
- Turbulence liikuttaa ääniä stereokuvassa ja muuttaa törmäystiheyttä.
- Bloom säätää nousua ja jälkisointia. Space tuo mukaan heijastuksia.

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

| 8 | Snow | Ilmava lumipöly |
| 9 | Sawdust | Ontot, lyhyet puuäänet |
| 10 | Flour | Pehmeä matala jauhopöly |
| 11 | Magnetic | Vaihtuvat harmoniset resonanssit |

Aiemman version tallennettu tila ladataan Classic-tilaan alkuperäisellä materiaalilla.
Material-valikko laajeni kahdeksasta kahteentoista. Tarkista vanhat DAW-automaatiot,
jos isäntä tallentaa valinnan normalisoituna. Classicissa vaihtoehdot 8–11 kiertävät
vanhan pankin alkuun. Uudet materiaalit kuuluvat Particles-moottorilla.

## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Poly_artefacts/Release-kansiosta.
Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 33 sekuntia ja jättää 12 sekuntia hännälle.
Numeeristen argumenttien järjestys on Cloud, Cohesion, Mass, Charge, Bloom, Collisions,
Space, Material (0–11), Particles, Tonality, Hardness, Size, Turbulence. Muut arvot ovat välillä 0–1.

Käytä argumenttia polymoly, classic tai demo 0–11 kuuntelukokeeseen.
Ensimmäiset 12 sekuntia ovat yksittäisiä säveliä, sitten neljä kuuden sekunnin sointua.
Viimeiset yhdeksän sekuntia jäävät jälkisoinnille.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render polymoly | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3

Testi tarkistaa hiljaisuuden, äänten kierrätyksen, lähtötason ja lyhyen hännän kolmella näytetaajuudella.

    g++ -O3 -std=c++20 test.cpp -o test-engine
    ./test-engine

## Käyttöliittymä 0.3.1

Pölyn Original-näkymässä on kolme tuttua ohjelmapainiketta. Pilven pisteiden määrä seuraa Cloud-säädintä ja hajonta Turbulence-säädintä. Standardinäkymässä samat ohjelmat löytyvät valikosta.

Yläpalkissa on kuusi standarditeemaa ja 75–200 % zoomaus. Set default tallentaa yhteisen teeman ja koon. Default seuraa yhteistä valintaa seuraavalla avauskerralla. Teema ja koko valitaan erikseen, ja kokovalikko näyttää todellisen koon. Ulkoasu on käyttäjäkohtainen. Äänipresetit ja automaatiot eivät sisällä teemaa.

**Uutta 0.3.1:ssä:** julkaisijan näkyvä nimi on Attic Workshop (ennen Vuohi). Pluginin tunniste ei muuttunut, joten vanhat projektit löytävät sen. Aiemmin valittu teema luetaan vanhasta asetuskansiosta. Yhteisestä kehyksestä tulivat näkyvä kytkin vaaleissa teemoissa, isännän mukana vaihtuva ohjelmavalikko, teemaa seuraavat työkaluvihjeet ja nollasta alkava kaari kaksisuuntaisissa säätimissä.

CMake hakee myös [UI-kirjaston](https://github.com/s2000591/kirjasto/blob/main/docs/PluginUI.md) lukitun version. Paikallinen kokeilu onnistuu lisäämällä konfigurointiin `-DFETCHCONTENT_SOURCE_DIR_KIRJASTO=C:/dev/kirjasto`. Pelkkä renderöijä toimii edelleen ilman JUCEa ja käyttöliittymää (`-DBUILD_PLUGIN=OFF`).
