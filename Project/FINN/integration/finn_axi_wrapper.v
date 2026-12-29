`timescale 1ns / 1ps

module finn_axi_wrapper (
    (* X_INTERFACE_PARAMETER = "ASSOCIATED_BUSIF S_AXI, ASSOCIATED_RESET s_axi_aresetn" *)
    input wire s_axi_aclk,

    (* X_INTERFACE_PARAMETER = "POLARITY ACTIVE_LOW" *)
    input wire s_axi_aresetn,

    input wire [11:0] s_axi_awaddr,
    input wire [2:0] s_axi_awprot,
    input wire s_axi_awvalid,
    output wire s_axi_awready,

    input wire [31:0] s_axi_wdata,
    input wire [3:0] s_axi_wstrb,
    input wire s_axi_wvalid,
    output wire s_axi_wready,

    output reg [1:0] s_axi_bresp,
    output reg s_axi_bvalid,
    input wire s_axi_bready,

    input wire [11:0] s_axi_araddr,
    input wire [2:0] s_axi_arprot,
    input wire s_axi_arvalid,
    output wire s_axi_arready,

    output reg [31:0] s_axi_rdata,
    output reg [1:0] s_axi_rresp,
    output reg s_axi_rvalid,
    input wire s_axi_rready
);

    reg [11:0] awaddr;
    reg aw_pending;

    reg [31:0] wdata;
    reg [3:0] wstrb;
    reg w_pending;

    reg [15:0] pixel_data;
    reg pixel_valid;
    wire pixel_ready;

    wire [7:0] prediction;
    wire prediction_valid;

    reg [7:0] digit;
    reg done;

    assign s_axi_awready =
        !aw_pending && !s_axi_bvalid;

    assign s_axi_wready =
        !w_pending && !s_axi_bvalid;

    assign s_axi_arready = !s_axi_rvalid;

    finn_accelerator_top accelerator (
        .ap_clk(s_axi_aclk),
        .ap_rst_n(s_axi_aresetn),

        .s_axis_tdata(pixel_data),
        .s_axis_tvalid(pixel_valid),
        .s_axis_tready(pixel_ready),

        .m_axis_tdata(prediction),
        .m_axis_tvalid(prediction_valid),
        .m_axis_tready(!done)
    );

    always @(posedge s_axi_aclk) begin
        if (!s_axi_aresetn) begin
            awaddr <= 0;
            aw_pending <= 0;
            wdata <= 0;
            wstrb <= 0;
            w_pending <= 0;

            s_axi_bvalid <= 0;
            s_axi_bresp <= 0;

            pixel_data <= 0;
            pixel_valid <= 0;

            digit <= 0;
            done <= 0;
        end else begin

            if (s_axi_awvalid && s_axi_awready) begin
                awaddr <= s_axi_awaddr;
                aw_pending <= 1;
            end

            if (s_axi_wvalid && s_axi_wready) begin
                wdata <= s_axi_wdata;
                wstrb <= s_axi_wstrb;
                w_pending <= 1;
            end

            if (pixel_valid && pixel_ready)
                pixel_valid <= 0;

            if (s_axi_bvalid && s_axi_bready)
                s_axi_bvalid <= 0;

            if (aw_pending && w_pending &&
                !s_axi_bvalid) begin

                case (awaddr)

                    12'h000: begin
                        if (wstrb[0] && wdata[0])
                            done <= 0;

                        aw_pending <= 0;
                        w_pending <= 0;
                        s_axi_bvalid <= 1;
                        s_axi_bresp <= 2'b00;
                    end

                    12'h004: begin
                        if (wstrb[1:0] != 2'b11) begin
                            aw_pending <= 0;
                            w_pending <= 0;
                            s_axi_bvalid <= 1;
                            s_axi_bresp <= 2'b10;
                        end else if (!pixel_valid ||
                                     pixel_ready) begin

                            pixel_data <= wdata[15:0];
                            pixel_valid <= 1;

                            aw_pending <= 0;
                            w_pending <= 0;
                            s_axi_bvalid <= 1;
                            s_axi_bresp <= 2'b00;
                        end
                    end

                    default: begin
                        aw_pending <= 0;
                        w_pending <= 0;
                        s_axi_bvalid <= 1;
                        s_axi_bresp <= 2'b10;
                    end

                endcase
            end

            if (prediction_valid && !done) begin
                digit <= prediction;
                done <= 1;
            end

        end
    end

    always @(posedge s_axi_aclk) begin
        if (!s_axi_aresetn) begin
            s_axi_rvalid <= 0;
            s_axi_rdata <= 0;
            s_axi_rresp <= 0;
        end else begin

            if (s_axi_rvalid && s_axi_rready)
                s_axi_rvalid <= 0;

            if (s_axi_arvalid && s_axi_arready) begin
                s_axi_rvalid <= 1;
                s_axi_rresp <= 2'b00;

                case (s_axi_araddr)

                    12'h000:
                        s_axi_rdata <=
                            {30'b0, !pixel_valid, done};

                    12'h008:
                        s_axi_rdata <=
                            {24'b0, digit};

                    default: begin
                        s_axi_rdata <= 0;
                        s_axi_rresp <= 2'b10;
                    end

                endcase
            end

        end
    end

endmodule