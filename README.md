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

Testé sur des ROM officielles : le checksum calculé correspond à celui stocké dans la ROM.

## Langage et outils

- **Langage** : C (compilé avec `gcc`)
- **Build** : `Makefile`

## Compilation et utilisation

```
make
./cartridge rom.gba
```

Exemple de sortie :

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

Le programme renvoie `84` en cas d'erreur (fichier introuvable, fichier trop petit ou aucun argument).

## Etape 2 :

À venir.