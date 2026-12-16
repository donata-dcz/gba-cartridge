// Bootstrap : premier code exécuté par la cartouche, juste après le header.
//
// @notes
//  - ce code est placé dans une section dédiée (.text.boot) pour que le
//    linker script puisse le mettre AVANT tout le reste (main, drivers...)
//  - le BIOS ne garantit pas l'état de la machine : on met en place la
//    stack nous-mêmes avant d'appeler du code C
//  - pas de gestion d'interruptions pour l'instant

.section .text.boot, "ax"
.global _bootstrap

//---
// Code area
//---

_bootstrap:
    // stack setup
    // @note
    // - la stack est utilisée "à l'envers" (elle descend), on la place
    //   donc à la fin de la WRAM on-chip (0x03000000 + 32Ko)
    // - 0x03007F00 laisse ~30Ko de stack (les derniers octets de la WRAM
    //   sont réservés à d'autres usages)
    ldr   r13, =hw_wram_stack_addr
    ldr   r13, [r13]

    // call main(void)
    // @note
    // - `bl` saute dans main() ET sauvegarde l'adresse de retour dans lr (r14)
    // - main() n'a pas d'argument : rien à mettre dans r0-r3
    bl    main

    // Waiting loop of death
    // @note
    // - on arrive ici si main() retourne (via `bx lr`)
death_loop:
    b     death_loop
    nop

//---
// Data area
//---

.balign 4
hw_wram_stack_addr:
    .long 0x03007F00
