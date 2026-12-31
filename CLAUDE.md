# Pluginin kehitysohje

Lue [käyttöliittymäsopimus](https://github.com/s2000591/kirjasto/blob/main/docs/PluginUI.md) ennen käyttöliittymämuutoksia. Tarkista myös CMakeLists.txt:n lukitun kirjasto-version docs/PluginUI.md sekä include/ui/PluginSurface.h. Paikallinen kopio on normaalisti build/_deps/kirjasto-src. Jos versiot eroavat, testaa ja päivitä lukitus erillisellä harkitulla muutoksella.

- Parametrit, tilatiedot, ohjelmat ja createEditor löytyvät Plugin.cpp:stä. Älä muuta niitä ulkoasun takia, paitsi editorin rakentamista. Pidä renderöijän ja DSP:n käännös JUCE-riippumattomana.
- Käytä yhteistä kh::ui::PluginSurface-kehystä. Säilytä tämän pluginin asetustunnus, aiempi toiminta ja mahdollinen oma Original. Pidä omat piirrokset ja soitinkohtaiset toiminnot täällä. Lisää yleiset osat ensin kirjastoon. Älä kopioi yhteisiä otsakkeita tähän repoon.
- Tarkista kaikki kuusi teemaa, zoomaus, ohjelmat, tallennus ja editorin uudelleenavaus. Aja Windows VST3- ja Standalone-käännökset sekä renderöintitesti. Raportoi erikseen käsin ja automaattisesti tarkistetut asiat. Päivitä README ja pidä AGENTS.md sekä CLAUDE.md keskenään samoina.

Pölyn Original on CloudPanel. Säilytä ohjelmien järjestys Particles, Pölymöly, Classic sekä materiaalien järjestys ja vanhan 32 tavun tilan muunnos. Käytä samoja parametreja molemmissa näkymissä.
