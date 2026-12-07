#include <stdio.h>
#include <stdlib.h>
#include <minirisc.h>

void minirisc_fetch(minirisc_t *mr){
    if(platform_read(mr->platform, PLATFORM_ACCESS_WORD, mr->PC, &mr->IR)!=0){
        /*si le platform_read echoue on met les var error et halt à 0
        pour que le prog sait qu'on a un erreur sinon le programme stocke l'instruction
        a executer dans mr->IR et il peut continuer a decoder et a s'executer */
        mr->error = 1;
        mr->halt = 1;
    }
}
