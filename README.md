# 🎮 Jocuri C++ & Raylib

Acest repository conține proiecte de jocuri 2D dezvoltate în **C++** folosind biblioteca **[Raylib](https://www.raylib.com/)**.

---

## 🎅 Crăciun la UniTBV: Misiunea din Brașov

### 📝 Game Description
**Crăciun la UniTBV: Misiunea din Brașov** este un joc 2D platformer festiv și dinamic, inspirat din viața studențească de la **Universitatea Transilvania din Brașov** și magia sărbătorilor de iarnă din inima Brașovului. Jucătorul preia rolul lui Moș Crăciun – student de onoare la UniTBV – având misiunea de a recupera cadourile pierdute și carnetele cu note de 10 pe treptele înzăpezite ale Colinei Universității, pe traseele abrupte de pe Muntele Tâmpa și până la clădirea istorică a Rectoratului UniTBV din centrul orașului.

Jocul îmbină elemente clasice de platformer de precizie (sărituri pe platforme mobile, zone cu gheață alunecoasă, trambuline festive) cu mecanici progresive de dificultate adaptate sesiunii studențești: **Boboc (Ușor)**, **Integralist (Mediu)** și **Licență Pro (Greu)**. Jocul dispune de un **cronometru live (timer)** care monitorizează timpul de parcurgere pentru fiecare nivel și timpul total de joc, stimulând viteza și rejucabilitatea (speedrunning).

| Main Menu | Gameplay |
| :---: | :---: |
| <img src="screenshots/menu.png" width="400"/> | <img src="screenshots/gameplay.png" width="400"/> |

### ✨ Features
* ⏱️ **Live Timer & Speedrun**: Cronometru în timp real integrat direct în HUD, pe ecranul de final de nivel, la Game Over și pe ecranul de Victorie.
* 🎓 **Tematică UniTBV & Brașov**: Niveluri dedicate locațiilor emblematice: *Campusul Colina & Corpul V*, *Muntele Tâmpa & Telecabina*, respectiv *Rectoratul UniTBV & Piața Sfatului*.
* 📈 **3 Moduri de Dificultate Progresive**:
  * 🟢 **Boboc (Easy)**: 5 vieți, viteză inamici 0.75x, necesită 50% din cadouri, multiplicator scor x1.0.
  * 🟡 **Integralist (Medium)**: 3 vieți, viteză normală, țurțuri căzători, necesită 75% din cadouri, multiplicator x1.5.
  * 🔴 **Licență Pro (Hard)**: 1 singură viață, inamici agili (1.35x), ghețuș extrem, necesită 100% din cadouri, multiplicator x2.5.
* 🎁 **Colectabile & Power-up-uri Speciale**:
  * ☕ *Cafea fierbinte de la automat*: boost temporar de viteză (Sugar & Caffeine Rush).
  * 📘 *Carnet de student cu 10*: reface o inimă / viață.
  * 📦 *Cadouri albastre UniTBV*: pachete tematice festive pentru deblocarea ieșirii.
* ❄️ **Fizică Avansată de Platformer**: Platforme de gheață cu inerție redusă, platforme mobile suspendate, trambuline elastice și platforme casante.
* 🎵 **Generare Procedurală Audio & Grafică**: Toate sprite-urile, texturile și efectele sonore (chiptune melodic de Crăciun, pași pe zăpadă, salturi, sunet de viteză) sunt sintetizate matematic și procedural în cod la pornire (zero dependențe de fișiere externe).
* 🌐 **Build WebAssembly (Web)**: Jocul rulează nativ atât pe Windows (desktop executabil `.exe`), cât și direct în browser prin Emscripten / WebAssembly pe GitHub Pages.

### 🎮 Controls
* **A / D** sau **Săgeți Stânga / Dreapta**: Deplasare personaj
* **Space / W / Săgeată Sus**: Săritură (înălțime variabilă: apăsare scurtă = salt mic, lungă = salt mare)
* **S / Săgeată Jos**: Coborâre de pe platformele suspendate
* **P** sau **ESC**: Pauză joc
* **R**: Restart nivel curent
* **M**: Mute / Unmute audio
* **F**: Comutare Fullscreen

### 👥 Autori & Credite
* **Luca Trandafir** & **Andrei Moldovan** - *Facultatea de Matematică și Informatică, Universitatea Transilvania din Brașov*

---

### 🚀 [Try it yourself / Joacă în Browser](https://lucatrandafir.github.io/JocPlatformer/)
