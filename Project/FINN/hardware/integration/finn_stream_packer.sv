module finn_stream_packer #(
    parameter IN_BITS = 2,
    parameter OUT_BITS = 32
)(
    input wire clk,
    input wire rst_n,

    input wire [IN_BITS-1:0] s_data,
    input wire s_valid,
    output wire s_ready,

    output wire [OUT_BITS-1:0] m_data,
    output wire m_valid,
    input wire m_ready
);

    localparam RATIO = OUT_BITS / IN_BITS;

    reg [OUT_BITS-1:0] buffer;
    integer count;
    reg full;

    assign s_ready = !full;
    assign m_valid = full;
    assign m_data = buffer;

    always @(posedge clk) begin
        if (!rst_n) begin
            buffer <= 0;
            count <= 0;
            full <= 0;
        end else begin
            if (full && m_ready) begin
                full <= 0;
                count <= 0;
            end

            if (s_valid && s_ready) begin
                buffer[count*IN_BITS +: IN_BITS] <= s_data;

                if (count == RATIO-1) begin
                    full <= 1;
                    count <= 0;
                end else begin
                    count <= count + 1;
                end
            end
        end
    end

endmodule
