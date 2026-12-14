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
            mr->regs[rd] = imm_U(mr->IR);
            break;
            
        case OP_AUIPC: 
            mr->regs[rd] = mr->PC + imm_U(mr->IR);
            break;

        /* Calcul avec immediat (format I) */
        case OP_ADDI: 
            mr->regs[rd] = mr->regs[rs1] + imm_I(mr->IR);
            break;

        case OP_SLTI: 
            mr->regs[rd] = ((int32_t)mr->regs[rs1] < imm_I(mr->IR)) ? 1 : 0;
            break;

        case OP_SLTIU: 
            mr->regs[rd] = (mr->regs[rs1] < (uint32_t)imm_I(mr->IR)) ? 1 : 0;
            break;

        case OP_XORI:
            mr->regs[rd] = mr->regs[rs1] ^ imm_I(mr->IR);
            break;

        case OP_ORI: 
            mr->regs[rd] = mr->regs[rs1] | imm_I(mr->IR);
            break; 

        case OP_ANDI: 
            mr->regs[rd] = mr->regs[rs1] & imm_I(mr->IR);
            break; 

        case OP_SLLI:  
            mr->regs[rd] = mr->regs[rs1] << (imm_I(mr->IR) & 0x1F);
            break;

        case OP_SRLI: 
            mr->regs[rd] = mr->regs[rs1] >> (imm_I(mr->IR) & 0x1F);
            break;

        case OP_SRAI:
            mr->regs[rd] = (int32_t)mr->regs[rs1] >> (imm_I(mr->IR) & 0x1F);
            break;


        /* Calcul registre-registre (format R) */
        case OP_ADD: 
            mr->regs[rd] = mr->regs[rs1] + mr->regs[rs2];
            break;
            
        case OP_SUB: 
            mr->regs[rd] = mr->regs[rs1] - mr->regs[rs2];
            break;
        case OP_SLL: 
            mr->regs[rd] = mr->regs[rs1] << (mr->regs[rs2] & 0x1F);
            break;

        case OP_SRL: 
            mr->regs[rd] = mr->regs[rs1] >> (mr->regs[rs2] & 0x1F);
            break;

        case OP_SRA:
            mr->regs[rd] = (int32_t)mr->regs[rs1] >> (mr->regs[rs2] & 0x1F);
            break;

        case OP_SLT: 
            mr->regs[rd] = (int32_t)mr->regs[rs1] < (int32_t)mr->regs[rs2] ? 1 : 0;
            break;

        case OP_SLTU: 
            mr->regs[rd] = mr->regs[rs1] < mr->regs[rs2] ? 1 : 0;
            break;

        case OP_XOR: 
            mr->regs[rd] = mr->regs[rs1] ^ mr->regs[rs2];
            break;

        case OP_OR: 
            mr->regs[rd] = mr->regs[rs1] | mr->regs[rs2];
            break;

        case OP_AND:
            mr->regs[rd] = mr->regs[rs1] & mr->regs[rs2];
            break;


        /* Sauts */
        case OP_JAL: 
        {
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

        case OP_JALR:{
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
            break;}


          
        case OP_BEQ: 
           if (mr->regs[rs1] == mr->regs[rd])
           /*on compare les deux registres rs1 et rd s'ils sont egaux on saute une distance 
        qui est deja presente dans les bits 20 a 31 sinon on fait rien on saute a pc+4*/ 
                mr->next_PC = mr->PC + imm_B(mr->IR);
            break;
        case OP_BNE: 
            if (mr->regs[rs1] != mr->regs[rd])
               /*on compare les deux registres rs1 et rd s'ils ne sont pas egaux on saute une distance 
        qui est deja presente dans les bits 20 a 31 sinon on fait rien on saute a pc+4*/ 
                mr->next_PC = mr->PC + imm_B(mr->IR);
            break;
        case OP_BLT:
           /*on fait une comparaison signée entre rs1 et rd si rs1<rd on saute une distance 
        qui est deja presente dans les bits 20 a 31 sinon on fait rien on saute a pc+4*/ 
        if ((int32_t)mr->regs[rs1] < (int32_t)mr->regs[rd])
                mr->next_PC = mr->PC + imm_B(mr->IR);
            break;
        case OP_BGE: 
         /*on fait une comparaison signée entre rs1 et rd si rs1>=rd on saute une distance 
        qui est deja presente dans les bits 20 a 31 sinon on fait rien on saute a pc+4*/ 
        if ((int32_t)mr->regs[rs1] >= (int32_t)mr->regs[rd])
                mr->next_PC = mr->PC + imm_B(mr->IR);
            break; 
        case OP_BLTU: 
         /*on compare les deux registres rs1 et rd si rs1<rd on saute une distance 
        qui est deja presente dans les bits 20 a 31 sinon on fait rien on saute a pc+4
        la difference entre cette instruction et OP_BLT est ce que la comparaison ici est non signée*/ 
        if (mr->regs[rs1] < mr->regs[rd])
                mr->next_PC = mr->PC + imm_B(mr->IR);
            break;
        case OP_BGEU:
         /*on compare les deux registres rs1 et rd si rs1>=rd on saute une distance 
        qui est deja presente dans les bits 20 a 31 sinon on fait rien on saute a pc+4
        la difference entre cette instruction et OP_BGE est ce que la comparaison ici est non signée*/ 
        if (mr->regs[rs1] >= mr->regs[rd])
                mr->next_PC = mr->PC + imm_B(mr->IR);
            break;


        /* Lectures memoire (format I) */
       case OP_LB: {
            uint32_t addr = mr->regs[rs1] + imm_I(mr->IR);
            /*rs1 est un registre quio contient l'adresse de base (bits 16..12)
            imm_I(mr->IR) : decalage (offset) ajoute a l'adresse (bits 31..20)
            on calcule l'adresse ou on veut lire de la memoire en additionant l'adr de rs1 avec l'offset */
            uint32_t val;
            if (platform_read(mr->platform, PLATFORM_ACCESS_BYTE, addr, &val) != 0) {
                /*on va a l'adresse calculé et on lit slt un octet et on le met dans le variable val*/
                mr->error = 1;
                mr->halt = 1;
                /*si l'operation ne marche pas en renvoie un erreur*/
                return;
            }

            mr->regs[rd] = (int32_t)(int8_t)(val & 0xFF);/*ds cette instr l'octet est vu comme signé
            donc qd on lit la valeur de l'octet on recopie le bit de signe sur les 32 bits donc valeur entre -128 et 127
            et on le met ds le registre rd*/
            break;
        }

        case OP_LH: {
            /*on fait la meme chose que OP_LB mais ici on lit deux octets et pas slt un*/
            uint32_t addr = mr->regs[rs1] + imm_I(mr->IR);
            uint32_t val;
            if (platform_read(mr->platform, PLATFORM_ACCESS_HALF, addr, &val) != 0) {
                mr->error = 1;
                mr->halt = 1;
                return;
            }
           /*  la valeur est vue comme signee (-32768..32767) */
            mr->regs[rd] = (int32_t)(int16_t)(val & 0xFFFF);
            break;
        }


        case OP_LW: {
            /*ici on lit 4 octets et puisqu'on lit 32 bits on n'a pas le probleme de signe*/
            uint32_t addr = mr->regs[rs1] + imm_I(mr->IR);
            uint32_t val;
            if (platform_read(mr->platform, PLATFORM_ACCESS_WORD, addr, &val) != 0) {
                mr->error = 1;
                mr->halt = 1;
                return;
            }
            mr->regs[rd] = val;
            break;
        }

      
        case OP_LBU: {
            uint32_t addr = mr->regs[rs1] + imm_I(mr->IR);
            uint32_t val;
            if (platform_read(mr->platform, PLATFORM_ACCESS_BYTE, addr, &val) != 0) {
                mr->error = 1;
                mr->halt = 1;
                return;
            }
            /*ici on fait la meme chose que l'instr OP_LB mais ici l'octet est considere comme non signe
            donc les 24 bits du haut sont mis a 0 donc valeur entre 0 et 255*/
            mr->regs[rd] = val & 0xFF;
            break;
        }

        case OP_LHU: {
            /*meme chose que OP_LBU mais on lit 2 octets les 16 bits du haut sont mis a 0 (valeur entre 0 et 65535) */
            uint32_t addr = mr->regs[rs1] + imm_I(mr->IR);
            uint32_t val;
            if (platform_read(mr->platform, PLATFORM_ACCESS_HALF, addr, &val) != 0) {
                mr->error = 1;
                mr->halt = 1;
                return;
            }
            mr->regs[rd] = val & 0xFFFF;
            break;
        }


        /* Ecritures memoire (format S) */
        case OP_SB: {
            uint32_t addr = mr->regs[rs1] + imm_S(mr->IR);
            if(platform_write(mr->platform, PLATFORM_ACCESS_BYTE, addr, mr->regs[rd] & 0xFF) 
            != 0) {
                mr->error = 1;
                mr->halt = 1;
                return;
            }
            break;
        }

      case OP_SH: {
           /*on prend 2 octets du registre pour les mettre dans 2 cases de la mémoire*/
            uint32_t addr = mr->regs[rs1] + imm_S(mr->IR);
              /*on calcule l'adresse */
              /* rd : ici c'est RS2, le registre dont on ecrit la valeur on garde seulement les 16 bits du bas de la valeur (& 0xFFFF)*/
            if (platform_write(mr->platform, PLATFORM_ACCESS_HALF, addr, mr->regs[rd] & 0xFFFF) != 0) {
                mr->error = 1;
                mr->halt = 1;
                return;
            }
            break;
        }

        case OP_SW: {
            /*ecrit 4 octets en memoire meme chose que SH, mais on ecrit le registre en entier */
            uint32_t addr = mr->regs[rs1] + imm_S(mr->IR);
            if (platform_write(mr->platform, PLATFORM_ACCESS_WORD, addr, mr->regs[rd]) != 0) {
                mr->error = 1;
                mr->halt = 1;
                return;
            }
            break;
        }


        /* Multiplication et division (format R) */
        case OP_MUL: 
            mr->regs[rd] = mr->regs[rs1] * mr->regs[rs2];
            break;

        case OP_MULH: 
            /* 32 bits de poids fort de rs1 (signe) x rs2 (signe) */
            mr->regs[rd] = (uint32_t)(((int64_t)(int32_t)mr->regs[rs1] * (int64_t)(int32_t)mr->regs[rs2]) >> 32);      
            break;

        case OP_MULHSU: 
            /* 32 bits de poids fort de rs1 (signe) x rs2 (non signe) */
            mr->regs[rd] = (uint32_t)(((int64_t)(int32_t)mr->regs[rs1] * (int64_t)mr->regs[rs2]) >> 32);
            break;

        case OP_MULHU:
            /* 32 bits de poids fort, non signe x non signe */
            mr->regs[rd] = (uint32_t)(((uint64_t)mr->regs[rs1] * (uint64_t)mr->regs[rs2]) >> 32);
            break;

        case OP_DIV: {
            int32_t a = (int32_t)mr->regs[rs1];/*le nombre qu'on divise, pris dans le registre rs1*/
            int32_t b = (int32_t)mr->regs[rs2];/*le diviseur, pris dans le registre rs2*/
            if (b == 0)
                mr->regs[rd] = 0xFFFFFFFF;/*div par 0 impossible donc qd le den est 0 on met -1 ds le reg*/
            else if (a == INT32_MIN && b == -1)/*Le calcul -2 147 483 648 / -1 devrait donner +2 147 483 648, qui est trop grand pour tenir dans 32 bits*/
                mr->regs[rd] = (uint32_t)INT32_MIN;
            else
                mr->regs[rd] = (uint32_t)(a / b);/*sinon on fait la div normale*/
            break;
        }

      
        case OP_DIVU: {
            /*  division non signee  rd = rs1 / rs2*/
            uint32_t a = mr->regs[rs1];
            uint32_t b = mr->regs[rs2];
            if (b == 0)
                mr->regs[rd] = 0xFFFFFFFF; /* Division par 0 le resultat vaut 0xFFFFFFFF (le plus grand nombre) */
            else
                mr->regs[rd] = a / b;
            break;
        }


        case OP_REM: {
            int32_t a = (int32_t)mr->regs[rs1];
            int32_t b = (int32_t)mr->regs[rs2];
            if (b == 0)
                mr->regs[rd] = (uint32_t)a; /*division par 0 : le reste vaut rs1*/
            else if (a == INT32_MIN && b == -1)/* INT32_MIN % -1 le reste vaut 0*/
                mr->regs[rd] = 0;
            else
                mr->regs[rd] = (uint32_t)(a % b);
            break;
        }

        case OP_REMU: {
            uint32_t a = mr->regs[rs1];
            uint32_t b = mr->regs[rs2];
            if (b == 0)
                mr->regs[rd] = a; / * Division par 0 : le reste vaut rs1 */
            else
                mr->regs[rd] = a % b;
            break;
        }


        /* Systeme */
        case OP_ECALL: 
        case OP_EBREAK:
            mr->halt = 1;
            return;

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
