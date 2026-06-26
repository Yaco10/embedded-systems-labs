module MemoriaDatos(
    input clk,
    input MemRead,
    input MemWrite,
    input [31:0] direccion,
    input [31:0] dato_escritura,
    output reg [31:0] dato_lectura
);

    reg [31:0] memoria [0:255];

    always @(*) begin
        if (MemRead)
            dato_lectura = memoria[direccion[31:2]];
        else
            dato_lectura = 0;
    end

    always @(posedge clk) begin
        if (MemWrite)
            memoria[direccion[31:2]] <= dato_escritura;
    end

endmodule