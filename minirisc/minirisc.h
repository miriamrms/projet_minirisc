#ifndef MINIRISC_PROCESSOR_H
#define MINIRISC_PROCESSOR_H

#include <inttypes.h>
#include "platform.h"

/* Codes operation */
typedef enum {
	/* Format U : constantes */
    OP_LUI    = 0x01,
    OP_AUIPC  = 0x02,

    /* Sauts */
    OP_JAL    = 0x03,  /* format J */
    OP_JALR   = 0x04,  /* format I */

	/* Branchements (format B) */
    OP_BEQ    = 0x05,
    OP_BNE    = 0x06,
    OP_BLT    = 0x07,
    OP_BGE    = 0x08,
    OP_BLTU   = 0x09,
    OP_BGEU   = 0x0A,

    /* Lectures memoire (format I) */
    OP_LB     = 0x0B,
    OP_LH     = 0x0C,
    OP_LW     = 0x0D,
    OP_LBU    = 0x0E,
    OP_LHU    = 0x0F,

    /* Ecritures memoire (format S) */
    OP_SB     = 0x10,
    OP_SH     = 0x11,
    OP_SW     = 0x12,

	/* Calcul avec immediat (format I) */
    OP_ADDI   = 0x13,
    OP_SLTI   = 0x14,
    OP_SLTIU  = 0x15,
    OP_XORI   = 0x16,
    OP_ORI    = 0x17,
    OP_ANDI   = 0x18,
    OP_SLLI   = 0x19,
    OP_SRLI   = 0x1A,
    OP_SRAI   = 0x1B,

    /* Calcul registre-registre (format R) */
    OP_ADD    = 0x1C,
    OP_SUB    = 0x1D,
    OP_SLL    = 0x1E,
    OP_SRL    = 0x1F,
    OP_SRA    = 0x20,
    OP_SLT    = 0x21,
    OP_SLTU   = 0x22,
    OP_XOR    = 0x23,
    OP_OR     = 0x24,
    OP_AND    = 0x25,

    /* Systeme */
    OP_ECALL  = 0x26,
    OP_EBREAK = 0x27,

    /* Multiplication et division (format R) */
    OP_MUL    = 0x38,
    OP_MULH   = 0x39,
    OP_MULHSU = 0x3A,
    OP_MULHU  = 0x3B,
    OP_DIV    = 0x3C,
    OP_DIVU   = 0x3D,
    OP_REM    = 0x3E,
    OP_REMU   = 0x3F

} minirisc_opcode_t;

/**
 * Processor object.
 */
typedef struct {
	uint32_t    PC;       // Program counter register
	uint32_t    IR;       // Instruction register
	uint32_t    next_PC;  // Value used to update the PC after the exec stage
	uint32_t    regs[32]; // General purpose registers, r0 is hardwired to 0
	platform_t *platform; // The platform this core is connected to
	int         halt;     // Stop the emulator when other than 0
	int         error;    // 0 if no error, 1 if an error occured
} minirisc_t;


/**
 * Allocate and initializes a new `minirisc_t` object.
 */
minirisc_t* minirisc_new(uint32_t initial_PC, platform_t *platform);

/**
 * Cleanup and free a `minirisc_t` object.
 */
void minirisc_free(minirisc_t *mr);

/**
 * Read the instruction pointed to by PC and place it in IR
 */
void minirisc_fetch(minirisc_t *mr);

/**
 * Decode the instruction in IR and execute it
 */
void minirisc_decode_and_execute(minirisc_t *mr);

/**
 * Run the processor:
 * minirisc_fetch() and minirisc_decode_and_execute()
 * in a loop while halt is false.
 * @return 0 if clean stop with the ebreak instruction, -1 if an error occured (e.g. misaligned or illegal memory access).
 */
int minirisc_run(minirisc_t *mr);

#endif /* MINIRISC_PROCESSOR_H */