module ALU(
    input [31:0] a,
    input [31:0] b,
    input [1:0] ALUOp,
    output reg [31:0] resultado,
    output Zero
);

    always @(*) begin
        case (ALUOp)
            2'b00: resultado = a + b;
            2'b01: resultado = a - b;
            2'b10: resultado = a + b;
            default: resultado = 0;
        endcase
    end

    assign Zero = (resultado == 0);

endmodule