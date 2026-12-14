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

/* Format I : imm[11:0] dans les bits 31..20, extension de signe. */
static int32_t imm_I(uint32_t ir) { return (int32_t)ir >> 20; }

/* Format S : imm[11:0] dans les bits 31..20, extension de signe. */
static int32_t imm_S(uint32_t ir) { return (int32_t)ir >> 20; }

/* Format B : imm[12:1] dans les bits 31..20, bit 0 a 0. */
static int32_t imm_B(uint32_t ir) { return ((int32_t)ir >> 19) & ~1; }

/* Format U : imm[31:12] dans les bits 31..12. */
static int32_t imm_U(uint32_t ir) { return (int32_t)(ir & 0xFFFFF000); }

/* Format J : imm[20:1] dans les bits 31..12, bit 0 a 0. */
static int32_t imm_J(uint32_t ir) { return ((int32_t)ir >> 11) & ~1; }

/* Decode l'instruction contenue dans IR et l'execute. */
void minirisc_decode_and_execute(minirisc_t *mr){

    /* Par defaut, on passe a l'instruction suivante (4 octets plus loin). */
    mr->next_PC = mr->PC + 4;

    /* Le code operation est dans les 7 bits de poids faible. */
    uint32_t opcode = mr->IR & 0x7F;          /* bits 6..0 */
    uint32_t rd     = (mr->IR >> 7)  & 0x1F;  /* bits 11..7 : RD (ou RS2 pour S et B) */
    uint32_t rs1    = (mr->IR >> 12) & 0x1F;  /* bits 16..12 : RS1 / RS */
    uint32_t rs2    = (mr->IR >> 17) & 0x1F;  /* bits 21..17 (format R) */

    switch(opcode) {

        /* Format U */
        case OP_LUI:
        case OP_AUIPC: 

        /* Calcul avec immediat (format I) */
        case OP_ADDI: 
        case OP_SLTI: 
        case OP_SLTIU: 
        case OP_XORI:
        case OP_ORI:  
        case OP_ANDI: 
        case OP_SLLI:  
        case OP_SRLI: 
        case OP_SRAI:


        /* Calcul registre-registre (format R) */
        case OP_ADD: 
        case OP_SUB: 
        case OP_SLL: 
        case OP_SRL: 
        case OP_SRA:
        case OP_SLT: 
        case OP_SLTU: 
        case OP_XOR: 
        case OP_OR: 
        case OP_AND:


        /* Sauts */
        case OP_JAL: 
              /* Les bits 31-12 de IR contiennent imm[20:1] (20 bits)
               On les extrait puis on decale de 1 a gauche le bit 0 de l'offset vaut toujours 0 */
            uint32_t offset = ((mr->IR >> 12) & 0xFFFFF) << 1;
            /* si le bit 20 vaut 1, l'offset est negatif on met les bits 21 a 31 a 1. */
            if (offset & (1u << 20)) {
                offset |= 0xFFE00000;
            }
            /* rd recoit l'adresse de retour */
            mr->regs[rd] = mr->PC + 4;
            /* la nouvelle adresse sera appliquee a la fin de la fonction par mr->PC = mr->next_PC. */
            mr->next_PC = mr->PC + offset;
            break;
        }
        case OP_JALR:
        /* immediat est sur les bits 31-20 (12 bits) */
            uint32_t offset = (mr->IR >> 20) & 0xFFF;

        /* Extension de signe : le bit de signe est le bit 11.
        S'il vaut 1, on met les bits 12 a 31 a 1. */
            if (offset & (1u << 11)) {
                offset |= 0xFFFFF000;
            }
        /* Adresse cible = rs + offset, avec le bit 0 force a 0.
        On la calcule AVANT d'ecrire dans rd, au cas ou rd == rs */
            uint32_t target = (mr->regs[rs1] + offset) & 0xFFFFFFFE;
            /* rd recoit l'adresse de retour. */
            mr->regs[rd] = mr->PC + 4;
            /* Saut vers la cible. */
            mr->next_PC = target;
            break;


        /* Branchements (format B) */
        case OP_BEQ: 
        
        case OP_BNE: 
        case OP_BLT:
        case OP_BGE: 
        case OP_BLTU: 
        case OP_BGEU:


        /* Lectures memoire (format I) */
        case OP_LB: 
        case OP_LH: 
        case OP_LW: 
        case OP_LBU: 
        case OP_LHU:


        /* Ecritures memoire (format S) */
        case OP_SB: 
        case OP_SH: 
        case OP_SW:


        /* Multiplication et division (format R) */
        case OP_MUL: 
        case OP_MULH: 
        case OP_MULHSU: 
        case OP_MULHU:
        case OP_DIV: 
        case OP_DIVU: 
        case OP_REM: 
        case OP_REMU:


        /* Systeme */
        case OP_ECALL: 
        case OP_EBREAK:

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
