# Simon Says — Arduino (LCD Keypad Shield)

Implémentation du jeu **Simon Says** sur Arduino Uno avec un écran LCD 16x2 et un LCD Keypad Shield. Le joueur doit mémoriser et reproduire une séquence de directions (UP, DOWN, LEFT, RIGHT) qui s'allonge à chaque niveau.

## Fonctionnement

1. L'écran affiche "Press SELECT" au démarrage
2. Une séquence de directions s'affiche une par une sur le LCD
3. Le joueur reproduit la séquence avec les boutons du shield
4. Si la réponse est correcte, le niveau augmente et une nouvelle direction s'ajoute
5. En cas d'erreur, l'écran affiche "GAME OVER!" avec le score

## Matériel requis

- Arduino Uno
- LCD Keypad Shield (écran LCD 16x2 + 6 boutons intégrés)

## Stack technique

| Composant | Détail |
|-----------|--------|
| Plateforme | Arduino Uno (ATmega328P) |
| Build system | PlatformIO |
| Langage | C++ (bare-metal, sans librairie Arduino standard) |
| Librairies custom | `HD44780` (LCD), `libADC` (lecture boutons), `uart_buffer` (port série) |

## Structure du projet

```
projet-final-arduino/
├── src/
│   └── main.cpp           # Logique principale du jeu
├── lib/
│   ├── HD44780/           # Driver écran LCD 16x2
│   ├── libADC/            # Lecture ADC (boutons du shield)
│   └── uart_buffer/       # Buffer UART pour le port série
├── include/
│   └── README
├── test/
│   └── README
└── platformio.ini         # Configuration PlatformIO (board: uno)
```

## Installation & Compilation

1. Installer [PlatformIO](https://platformio.org/) (extension VS Code ou CLI)
2. Cloner le projet :
```bash
git clone https://github.com/DIRIDOLLOU/projet-arduino-simon-says.git
cd projet-arduino-simon-says
```
3. Compiler et flasher l'Arduino :
```bash
pio run --target upload
```

## Auteur

**DIRIDOLLOU** — [github.com/DIRIDOLLOU](https://github.com/DIRIDOLLOU)
