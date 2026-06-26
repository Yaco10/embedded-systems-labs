# Simple RISC Single-Cycle Processor

## English

This Verilog project implements a simple single-cycle RISC processor inspired by MIPS. All stages of the instruction cycle (fetch, decode, execute, memory access, and write-back) complete in one clock cycle.

The design is modular: each hardware block lives in its own file under `components/`, and the top-level module `ProcesadorUniciclo` in `SimpleRISC.v` wires them together.

### Instruction Set (ISA)

| Instruction | Opcode | Description |
| --- | --- | --- |
| `ADD` | `000000` (R-type) | `rd = rs + rt` |
| `SUB` | `000000` (R-type, funct `100010`) | `rd = rs - rt` |
| `ADDI` | `001000` | `rt = rs + immediate` |
| `LW` | `100011` | Load word from data memory into a register |
| `SW` | `101011` | Store register value into data memory |
| `BEQ` | `000100` | Branch if `rs == rt` |

### Architecture

```
┌─────────────┐     ┌──────────────────┐     ┌───────────────┐
│  PC (reg)   │────▶│ Instruction Mem  │────▶│ Control Unit  │
└─────────────┘     └──────────────────┘     └───────┬───────┘
       ▲                                              │
       │                                              ▼
       │              ┌───────────────┐     ┌───────────────────┐
       │              │ Register File │◀───▶│        ALU        │
       │              └───────────────┘     └─────────┬─────────┘
       │                                              │
       │              ┌───────────────┐               │
       └──────────────│  Data Memory  │◀──────────────┘
                      └───────────────┘
```

### Components

| File | Module | Role |
| --- | --- | --- |
| `SimpleRISC.v` | `ProcesadorUniciclo` | Top-level processor: connects all blocks and updates the PC |
| `components/controlUnit.v` | `UnidadControl` | Decodes the opcode and generates control signals |
| `components/registerFile.v` | `BancoRegistros` | 32 general-purpose registers (x0 is hardwired to 0 on write) |
| `components/ALU.v` | `ALU` | Arithmetic/logic unit: add, subtract, and zero flag |
| `components/instructionMemory.v` | `MemoriaInstrucciones` | Read-only memory with a sample program preloaded |
| `components/dataMemory.v` | `MemoriaDatos` | Read/write data memory for `LW` and `SW` |

### Sample Program

`MemoriaInstrucciones` ships with a small test program:

```
addi $1, $0, 5      # $1 = 5
addi $2, $0, 10     # $2 = 10
add  $3, $1, $2     # $3 = 15
```

### How to Simulate

Compile all modules together with any Verilog simulator (Icarus Verilog, ModelSim, Vivado, etc.):

```bash
iverilog -o sim SimpleRISC.v components/*.v
vvp sim
```

You will need a testbench that drives `clk` and `reset` to observe the processor in action.

---

## Español

Este proyecto en Verilog implementa un procesador RISC uniciclo simple inspirado en MIPS. Todas las etapas del ciclo de instrucción (fetch, decode, execute, memoria y write-back) se completan en un solo ciclo de reloj.

El diseño es modular: cada bloque de hardware está en su propio archivo dentro de `components/`, y el módulo de nivel superior `ProcesadorUniciclo` en `SimpleRISC.v` los conecta entre sí.

### Conjunto de Instrucciones (ISA)

| Instrucción | Opcode | Descripción |
| --- | --- | --- |
| `ADD` | `000000` (tipo R) | `rd = rs + rt` |
| `SUB` | `000000` (tipo R, funct `100010`) | `rd = rs - rt` |
| `ADDI` | `001000` | `rt = rs + inmediato` |
| `LW` | `100011` | Carga una palabra de memoria de datos a un registro |
| `SW` | `101011` | Guarda el valor de un registro en memoria de datos |
| `BEQ` | `000100` | Salta si `rs == rt` |

### Arquitectura

El procesador sigue el modelo clásico de cinco etapas en un solo ciclo:

1. **Fetch** — el PC apunta a `MemoriaInstrucciones` y trae la instrucción actual.
2. **Decode** — `UnidadControl` decodifica el opcode y `BancoRegistros` lee los operandos.
3. **Execute** — la `ALU` opera sobre los datos (suma, resta o comparación para BEQ).
4. **Memory** — `MemoriaDatos` lee o escribe si la instrucción es `LW` o `SW`.
5. **Write-back** — el resultado de la ALU o de memoria se escribe en el registro destino.

### Componentes

| Archivo | Módulo | Función |
| --- | --- | --- |
| `SimpleRISC.v` | `ProcesadorUniciclo` | Procesador de nivel superior: conecta todos los bloques y actualiza el PC |
| `components/controlUnit.v` | `UnidadControl` | Decodifica el opcode y genera las señales de control |
| `components/registerFile.v` | `BancoRegistros` | 32 registros de propósito general (x0 no se escribe) |
| `components/ALU.v` | `ALU` | Unidad aritmético-lógica: suma, resta y bandera Zero |
| `components/instructionMemory.v` | `MemoriaInstrucciones` | Memoria de solo lectura con un programa de ejemplo precargado |
| `components/dataMemory.v` | `MemoriaDatos` | Memoria de datos lectura/escritura para `LW` y `SW` |

### Programa de Ejemplo

`MemoriaInstrucciones` incluye un programa de prueba:

```
addi $1, $0, 5      # $1 = 5
addi $2, $0, 10     # $2 = 10
add  $3, $1, $2     # $3 = 15
```

### Cómo Simular

Compilá todos los módulos juntos con cualquier simulador Verilog (Icarus Verilog, ModelSim, Vivado, etc.):

```bash
iverilog -o sim SimpleRISC.v components/*.v
vvp sim
```

Necesitás un testbench que genere `clk` y `reset` para observar el procesador en acción.
