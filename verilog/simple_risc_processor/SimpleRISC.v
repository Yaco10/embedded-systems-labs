// Procesador uniciclo simple en Verilog
// ISA reducida estilo MIPS:
// ADD, SUB, ADDI, LW, SW, BEQ

module ProcesadorUniciclo(
    input clk,
    input reset
);

    reg [31:0] PC;

    wire [31:0] instruccion;
    wire [5:0] opcode;
    wire [4:0] rs, rt, rd;
    wire [15:0] inmediato;
    wire [31:0] inmediato_ext;

    wire [31:0] dato_rs;
    wire [31:0] dato_rt;
    wire [31:0] entrada_alu_b;
    wire [31:0] resultado_alu;
    wire [31:0] dato_memoria;

    wire RegDst;
    wire ALUSrc;
    wire MemToReg;
    wire RegWrite;
    wire MemRead;
    wire MemWrite;
    wire Branch;
    wire [1:0] ALUOp;

    wire Zero;

    wire [4:0] registro_destino;
    wire [31:0] dato_a_escribir;

    // =====================
    // FETCH
    // =====================

    MemoriaInstrucciones MI(
        .direccion(PC),
        .instruccion(instruccion)
    );

    // =====================
    // DECODE
    // =====================

    assign opcode = instruccion[31:26];
    assign rs = instruccion[25:21];
    assign rt = instruccion[20:16];
    assign rd = instruccion[15:11];
    assign inmediato = instruccion[15:0];

    assign inmediato_ext = {{16{inmediato[15]}}, inmediato};

    UnidadControl UC(
        .opcode(opcode),
        .RegDst(RegDst),
        .ALUSrc(ALUSrc),
        .MemToReg(MemToReg),
        .RegWrite(RegWrite),
        .MemRead(MemRead),
        .MemWrite(MemWrite),
        .Branch(Branch),
        .ALUOp(ALUOp)
    );

    BancoRegistros BR(
        .clk(clk),
        .RegWrite(RegWrite),
        .rs(rs),
        .rt(rt),
        .rd(registro_destino),
        .dato_escritura(dato_a_escribir),
        .dato_rs(dato_rs),
        .dato_rt(dato_rt)
    );

    assign registro_destino = RegDst ? rd : rt;

    // =====================
    // EXECUTE
    // =====================

    assign entrada_alu_b = ALUSrc ? inmediato_ext : dato_rt;

    ALU alu(
        .a(dato_rs),
        .b(entrada_alu_b),
        .ALUOp(ALUOp),
        .resultado(resultado_alu),
        .Zero(Zero)
    );

    // =====================
    // MEMORY
    // =====================

    MemoriaDatos MD(
        .clk(clk),
        .MemRead(MemRead),
        .MemWrite(MemWrite),
        .direccion(resultado_alu),
        .dato_escritura(dato_rt),
        .dato_lectura(dato_memoria)
    );

    // =====================
    // WRITE BACK
    // =====================

    assign dato_a_escribir = MemToReg ? dato_memoria : resultado_alu;

    // =====================
    // UPDATE PC
    // =====================

    always @(posedge clk or posedge reset) begin
        if (reset) begin
            PC <= 0;
        end else begin
            if (Branch && Zero)
                PC <= PC + 4 + (inmediato_ext << 2);
            else
                PC <= PC + 4;
        end
    end

endmodule