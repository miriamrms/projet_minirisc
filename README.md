# Architecture-des-Ordinateurs

Émulateur du processeur **Mini-RISC** écrit en C (projet du cours d'Architecture des ordinateurs, ENSTA).

## 🛠️ Compilation

Depuis le dossier `projet_minirisc/` :

```sh
make -C minirisc   # compile mon émulateur  -> minirisc/build/minirisc
make -C gold_vm    # compile l'émulateur de référence du prof -> gold_vm/gold_vm
```

- `make -C minirisc clean` supprime le dossier `build/` pour tout recompiler de zéro.

## 📝 Instructions

Les tableaux ci-dessous montrent l'état des instructions du Mini-RISC, classées par format d'encodage (Tableaux 2 et 3 du PDF « 05 - ISA Mini-RISC »).

Légende : ✅ fait · ⬜ à faire

### Format R : registre-registre

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `ADD` | ✅ | ⬜ | ⬜ |
| 2 | `SUB` | ✅  | ⬜ | ⬜ |
| 3 | `SLL` | ✅  | ⬜ | ⬜ |
| 4 | `SRL` | ✅  | ⬜ | ⬜ |
| 5 | `SRA` | ✅  | ⬜ | ⬜ |
| 6 | `SLT` | ✅  | ⬜ | ⬜ |
| 7 | `SLTU` | ✅  | ⬜ | ⬜ |
| 8 | `XOR` | ✅  | ⬜ | ⬜ |
| 9 | `OR` | ✅  | ⬜ | ⬜ |
| 10 | `AND` | ✅  | ⬜ | ⬜ |

#### Multiplication et division

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `MUL` | ⬜ | ⬜ | ⬜ |
| 2 | `MULH` | ⬜ | ⬜ | ⬜ |
| 3 | `MULHSU` | ⬜ | ⬜ | ⬜ |
| 4 | `MULHU` | ⬜ | ⬜ | ⬜ |
| 5 | `DIV` | ⬜ | ⬜ | ⬜ |
| 6 | `DIVU` | ⬜ | ⬜ | ⬜ |
| 7 | `REM` | ⬜ | ⬜ | ⬜ |
| 8 | `REMU` | ⬜ | ⬜ | ⬜ |

### Format I : immédiat

#### Calcul avec immédiat

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `ADDI` | ✅ | ⬜ | ⬜ |
| 2 | `SLTI` | ✅ | ⬜ | ⬜ |
| 3 | `SLTIU` | ✅ | ⬜ | ⬜ |
| 4 | `XORI` | ✅ | ⬜ | ⬜ |
| 5 | `ORI` | ✅ | ⬜ | ⬜ |
| 6 | `ANDI` | ✅ | ⬜ | ⬜ |
| 7 | `SLLI` | ✅ | ⬜ | ⬜ |
| 8 | `SRLI` | ✅ | ⬜ | ⬜ |
| 9 | `SRAI` | ✅ | ⬜ | ⬜ |

#### Lectures mémoire

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `LB` | ⬜ | ⬜ | ⬜ |
| 2 | `LH` | ⬜ | ⬜ | ⬜ |
| 3 | `LW` | ⬜ | ⬜ | ⬜ |
| 4 | `LBU` | ⬜ | ⬜ | ⬜ |
| 5 | `LHU` | ⬜ | ⬜ | ⬜ |

#### Saut indirect

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `JALR` | ⬜ | ⬜ | ⬜ |

### Format S : écritures mémoire

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `SB` | ✅ | ⬜ | ⬜ |
| 2 | `SH` | ⬜ | ⬜ | ⬜ |
| 3 | `SW` | ⬜ | ⬜ | ⬜ |

### Format B : branchements

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `BEQ` | ⬜ | ⬜ | ⬜ |
| 2 | `BNE` | ⬜ | ⬜ | ⬜ |
| 3 | `BLT` | ⬜ | ⬜ | ⬜ |
| 4 | `BGE` | ⬜ | ⬜ | ⬜ |
| 5 | `BLTU` | ⬜ | ⬜ | ⬜ |
| 6 | `BGEU` | ⬜ | ⬜ | ⬜ |

### Format U : constantes

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `LUI` | ✅ | ⬜ | ⬜ |
| 2 | `AUIPC` | ✅ | ⬜ | ⬜ |

### Format J : saut

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `JAL` | ⬜ | ⬜ | ⬜ |

### Sans champs : système

| # | Instruction | Implémentée | Testée | Fonctionne |
|:-:|:-----------:|:-----------:|:------:|:----------:|
| 1 | `EBREAK` | ✅ | ⬜ | ⬜ |
| 2 | `ECALL (non demandée)` | ⬜ | ⬜ | ⬜ |

> Les instructions d'interruption (`RETI`, `WFI`, `CSRR*`) ne font pas partie du projet pour l'instant.
