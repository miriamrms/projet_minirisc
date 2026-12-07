#include <stdio.h>
#include <stdlib.h>
#include "minirisc.h"


/* Allocate and initializes a new `minirisc_t` object. */
minirisc_t* minirisc_new(uint32_t initial_PC, platform_t *platform) {
    
    /* Allocation de la structure du processeur. */
    minirisc_t *mr = malloc(sizeof(minirisc_t));
    if(mr == NULL) return NULL;

    /* Tous les registres generaux commencent a 0 (r0 vaut toujours 0). */
    for(int i=0; i<32; i++) {
        mr->regs[i] = 0;
    }

    /* Le PC demarre a l'adresse du programme (0x80000000). */
    mr->PC = initial_PC;
    mr->IR = 0;
    mr->next_PC = 0;

    /* Pointeur vers la plateforme (memoire + peripheriques). */
    mr->platform = platform;
    
    mr->halt = 0;
    mr->error = 0;

    return mr;
}

void minirisc_free(minirisc_t *mr){
    free(mr);
}

/**
 * Read the instruction pointed to by PC and place it in IR
 */
void minirisc_fetch(minirisc_t *mr){
    if(platform_read(mr->platform, PLATFORM_ACCESS_WORD, mr->PC, &mr->IR)!=0){
        /*si le platform_read echoue on met les var error et halt à 0
        pour que le prog sait qu'on a un erreur sinon le programme stocke l'instruction
        a executer dans mr->IR et il peut continuer a decoder et a s'executer */
        mr->error = 1;
        mr->halt = 1;
    }
}

/* Decode l'instruction contenue dans IR et l'execute. */
void minirisc_decode_and_execute(minirisc_t *mr){

    /* Par defaut, on passe a l'instruction suivante (4 octets plus loin). */
    mr->next_PC = mr->PC + 4;

    /* Le code operation est dans les 7 bits de poids faible. */
    uint32_t opcode = mr->IR & 0x7F;

    switch(opcode) {

        

        default:
            /* Instruction inconnue : on arrete avec une erreur. */
            mr->error = 1;
            mr->halt = 1;
            return;
    }

    /* Passage a l'instruction suivante. */
    mr->PC = mr->next_PC;

    /* r0 vaut toujours 0, meme si une instruction a ecrit dedans. */
    mr->regs[0] = 0;

}

/**
 * Run the processor:
 * minirisc_fetch() and minirisc_decode_and_execute()
 * in a loop while halt is false.
 * @return 0 if clean stop with the ebreak instruction, -1 if an error occured (e.g. misaligned or illegal memory access).
 */
int minirisc_run(minirisc_t *mr) {
    while(!mr->halt) {
        minirisc_fetch(mr);
        if (mr->halt) break;
        minirisc_decode_and_execute(mr);
    }
    return mr->error ? -1 : 0;
}
