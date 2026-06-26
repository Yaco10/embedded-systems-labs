module BancoRegistros(
    input clk,
    input RegWrite,
    input [4:0] rs,
    input [4:0] rt,
    input [4:0] rd,
    input [31:0] dato_escritura,
    output [31:0] dato_rs,
    output [31:0] dato_rt
);

    reg [31:0] registros [0:31];

    assign dato_rs = registros[rs];
    assign dato_rt = registros[rt];

    always @(posedge clk) begin
        if (RegWrite && rd != 0)
            registros[rd] <= dato_escritura;
    end

endmodule