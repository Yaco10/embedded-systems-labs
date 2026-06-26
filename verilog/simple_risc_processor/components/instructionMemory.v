module MemoriaInstrucciones(
    input [31:0] direccion,
    output [31:0] instruccion
);

    reg [31:0] memoria [0:255];

    initial begin
        // Programa de ejemplo:
        // addi $1, $0, 5
        // addi $2, $0, 10
        // add  $3, $1, $2

        memoria[0] = 32'b001000_00000_00001_0000000000000101;
        memoria[1] = 32'b001000_00000_00010_0000000000001010;
        memoria[2] = 32'b000000_00001_00010_00011_00000_100000;
    end

    assign instruccion = memoria[direccion[31:2]];

endmodule