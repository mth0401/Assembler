# Assembler

A small assembler, written in C, that turns assembly programs into 16-bit machine code for the CPU emulator in `../CPU`. Each instruction is built up one bit at a time using the same `bit` and `word16` helpers the CPU uses.

## Files

| File | Purpose |
|------|---------|
| `assembler.c` | Parses each line, checks the operands, and writes the encoded instruction |
| `word16.c` / `word16.h` | 16-bit word helpers; each instruction is built in a `word16` |
| `bit.c` / `bit.h` | The `bit` type and single-bit logic |
| `word32.c` / `word32.h` | 32-bit word helpers shared with the CPU (not used by the assembler itself) |
| `test*` | Test programs, each next to its assembled `.out` file |
| `testBig.expected` | The output the CPU should print for `testBig` |
| `testBig_annotated.py` | Generates `testBig` from a commented, labeled version and prints its expected output |

## Building

```
gcc -std=c17 -Wall *.c -o assembler
```

## Running

Pass one assembly file. The output goes next to it, with `.out` added to the name, and replaces any existing file of that name:

```
./assembler testFactorial        # creates testFactorial.out
```

Then run the result on the CPU (see `../CPU/README.md` for building it):

```
../CPU/cpu testFactorial.out
```

```
Value in register 5: 120
```

## Writing a program

Write one instruction per line, with words separated by spaces. Operands go source first, destination last. This program adds two numbers and prints the result, 15:

```
copy 1 r1
copy 14 r2
add r1 r2
syscall 2
halt
```

- Registers are `r0` to `r31`.
- Instruction names are case-sensitive (`leftShift`, not `leftshift`).
- Blank lines are allowed and don't count as instructions.
- Comments, labels, and tabs are not supported, and files need Unix (LF) line endings.
- With no labels, branch and call offsets are counted by hand, starting from the instruction after the branch or call. `beq 2` skips the next two instructions, and `bne -5` jumps back to the instruction four lines above the `bne`.

## Instructions

| Instructions | Operands |
|---|---|
| `add`, `and`, `multiply`, `leftShift`, `subtract`, `or`, `rightShift`, `compare`, `load`, `copy` | Register or 5-bit immediate (-16 to 15), then a register |
| `store` | Two registers |
| `call`, `ble`, `blt`, `bge`, `bgt`, `beq`, `bne` | One 11-bit immediate offset (-1024 to 1023) |
| `syscall` | One 11-bit immediate: 0–31 prints that register, 32 prints memory |
| `halt`, `return` | None |

`../CPU/README.md` lists what each instruction does and its opcode.

## Encoding

Every instruction becomes one line of 16 `0`s and `1`s, with bit 0 on the left. Negative immediates are stored in two's complement.

| Format | Bits 0–4 | Bit 5 | Bits 6–10 | Bits 11–15 |
|---|---|---|---|---|
| Two registers | opcode | 0 | source register | destination register |
| Immediate and register | opcode | 1 | 5-bit immediate | destination register |
| Call, syscall, branches | opcode | 11-bit immediate (bits 5–15) | | |
| `halt`, `return` | opcode | 0 | 0 | 0 |

For example:

| Assembly | Machine code | Split into fields |
|---|---|---|
| `add r1 r2` | `0000100000100010` | `00001 0 00001 00010` |
| `add 1 r2` | `0000110000100010` | `00001 1 00001 00010` |
| `bne -5` | `1000111111111011` | `10001 11111111011` |

## Errors

On an unknown instruction or a bad operand, the assembler prints a message and exits with status 1. The message has no line number, but the `.out` file normally holds the instructions before the bad line, so its line count shows how far the assembler got.

Known limitations:

- An out-of-range immediate, such as `add 16 r1`, is reported as `Missing operand(s)!`.
- Some messages name the wrong instruction. A bad branch offset mentions Call/Return, and an operand after `return` mentions `halt`.
- `store` with only one operand prints `Missing operand(s)` but keeps going and writes an incomplete instruction.
- Extra words after a two-operand instruction are ignored.
- Running with no file name exits without printing anything.

## Test programs

`../CPU/README.md` describes what each test program checks and its expected output.
