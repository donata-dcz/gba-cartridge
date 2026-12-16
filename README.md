# GBA Cartridge

Découverte de la **Game Boy Advance** et de sa cartouche, à travers un "User Group" sur la Game Boy Advance.
À terme, l'objectif est de créer **notre propre cartouche** et un outil de diagnostic matériel pour la console.

## Etape 1 : SDK et lecture du header

- Outil en ligne de commande qui lit le header d'une ROM GBA et l'affiche
- Décodage de l'instruction d'entrée (`0xea00002e` → `b 0xc0`)
- Vérification de la valeur fixe `0x96`
- Vérification des octets réservés
- Calcul et vérification du checksum
- Gestion des erreurs (fichier absent, fichier trop petit)

## Etape 2 : génération du header et bootstrap

- Commande `hdr gen` : ajoute un header valide devant un binaire (entry, logo, titre, valeur fixe, checksum)
- Le logo Nintendo est copié depuis une ROM officielle (option `-l`)
- `boot/bootstrap.S` : code assembleur ARM fourni par le sujet, qui remplit l'écran de rouge
- `boot/gba.ld` : linker script fourni par le sujet, qui place le code à `0x080000c0`, juste après le header
- Règle `make rom` : compile avec `arm-none-eabi-gcc`, extrait le binaire avec `objcopy`, puis ajoute le header avec `hdr gen`

## Etape 3 : stack, `main()` en C et driver écran

- `boot/bootstrap.S` : met en place la **stack** (`r13` = `0x03007F00`, fin de la WRAM on-chip) puis appelle `main()` avec `bl`
- `kernel/main.c` : la fonction `main(void)`, qui initialise l'écran et le remplit en rouge
- **Correction du linker script** : `_bootstrap` est dans sa propre section (`.text.boot`) et `gba.ld` la place en premier, quel que soit l'ordre des fichiers compilés (sinon `main()` se retrouve à `0x080000c0` et la cartouche plante)
- `kernel/driver/display.c` : premier driver, avec `dinit()` (mode 3 + background 2) et `dclear()` (remplit la VRAM d'une couleur)
- `kernel/include/` : `types.h` (`u8`, `u16`, `u32`...), `display.h` (`D_WIDTH`, `D_HEIGHT`, `color_t`, couleurs, `C_RGB`)
- `make rom` compile maintenant le bootstrap **et** le kernel, et génère `gba.map` pour vérifier l'ordre des symboles

## Compilation et utilisation

```
make
./cartridge hdr dump rom.gba
./cartridge hdr gen -b binaire.bin -o sortie.gba [-n NOM] [-l ROM_OFFICIELLE]
```

Options de `hdr gen` :

| Option | Rôle |
|--------|------|
| `-b`, `--binary` | binaire à mettre dans la cartouche (obligatoire) |
| `-o`, `--output` | fichier ROM généré (obligatoire) |
| `-n`, `--name` | nom interne de la cartouche (défaut : nom du binaire sans extension) |
| `-l`, `--logo` | ROM officielle dont copier le logo Nintendo (sans elle, le logo est à zéro et la console refusera la cartouche) |

Générer la cartouche (bootstrap + kernel) :

```
make rom LOGO_ROM="rom.gba"
./cartridge hdr dump test.gba
```

Exemple de sortie de `hdr dump` :

```
  rom.gba:
  ├── entry
  │   ├── valid: valid
  │   ├── raw: 0xea00002e
  │   └── opcode: b 0xc0
  ├── game title: SUPER MARIOB
  ├── game code: AA2E
  ├── marker code: 01
  ├── fixed value: valid (96h)
  ├── unit code: 00
  ├── device type: 00h
  ├── reserved: valid
  ├── software_ver: 00h
  └── checksum:
      ├── valid: valid
      ├── rom: 8e
      └── our: 8e
```

Le programme renvoie `84` en cas d'erreur (fichier introuvable, fichier trop petit, option invalide ou aucun argument).

## Langage et outils

- **Langage** : C (outil `cartridge` compilé avec `gcc`, kernel compilé avec `arm-none-eabi-gcc`) et assembleur ARM (bootstrap)
- **Build** : `Makefile`
- **Cross-compilation** : `arm-none-eabi-gcc` et `arm-none-eabi-newlib` (pour `make rom`)
- **Debug du linker** : `gba.map`, généré par `make rom`
