module finn_accelerator_top (
    input wire ap_clk,
    input wire ap_rst_n,

    input wire [15:0] s_axis_tdata,
    input wire s_axis_tvalid,
    output wire s_axis_tready,

    output wire [7:0] m_axis_tdata,
    output wire m_axis_tvalid,
    input wire m_axis_tready
);

    wire [7:0] th_data;
    wire th_valid, th_ready;

    Thresholding_rtl_0 #(
        .THRESHOLDS_PATH("B:/Documents/Github/AHE_WS26_TEAM_A4/Project/FINN/hardware/layers/Thresholding_rtl_0/Thresholding_rtl_0_")
    ) thresholding (
        .ap_clk(ap_clk),
        .ap_rst_n(ap_rst_n),

        .s_axilite_AWVALID(1'b0),
        .s_axilite_AWADDR('0),
        .s_axilite_WVALID(1'b0),
        .s_axilite_WDATA('0),
        .s_axilite_WSTRB('0),
        .s_axilite_BREADY(1'b0),
        .s_axilite_ARVALID(1'b0),
        .s_axilite_ARADDR('0),
        .s_axilite_RREADY(1'b0),

        .in1_V_TVALID(1'b0),
        .in1_V_TDATA('0),

        .in0_V_TDATA(s_axis_tdata),
        .in0_V_TVALID(s_axis_tvalid),
        .in0_V_TREADY(s_axis_tready),

        .out0_V_TDATA(th_data),
        .out0_V_TVALID(th_valid),
        .out0_V_TREADY(th_ready)
    );

    wire [223:0] a0_data;
    wire a0_valid, a0_ready;

    wire [223:0] w0_data;
    wire w0_valid, w0_ready;

    wire [7:0] y0_data;
    wire y0_valid, y0_ready;

    finn_stream_packer #(
        .IN_BITS(4),
        .OUT_BITS(224)
    ) packer_0 (
        .clk(ap_clk),
        .rst_n(ap_rst_n),

        .s_data(th_data[3:0]),
        .s_valid(th_valid),
        .s_ready(th_ready),

        .m_data(a0_data),
        .m_valid(a0_valid),
        .m_ready(a0_ready)
    );

    MVAU_hls_0_memstream_wrapper #(
        .INIT_FILE("B:/Documents/Github/AHE_WS26_TEAM_A4/Project/FINN/hardware/windows_rtl/MVAU_hls_0/memblock.dat")
    ) weights_0 (
        .ap_clk(ap_clk),
        .ap_clk2x(ap_clk),
        .ap_rst_n(ap_rst_n),

        .s_axilite_AWVALID(1'b0),
        .s_axilite_AWPROT('0),
        .s_axilite_AWADDR('0),
        .s_axilite_WVALID(1'b0),
        .s_axilite_WDATA('0),
        .s_axilite_WSTRB('0),
        .s_axilite_BREADY(1'b0),
        .s_axilite_ARVALID(1'b0),
        .s_axilite_ARPROT('0),
        .s_axilite_ARADDR('0),
        .s_axilite_RREADY(1'b0),

        .s_axis_0_tvalid(1'b0),
        .s_axis_0_tdata('0),

        .m_axis_0_tdata(w0_data),
        .m_axis_0_tvalid(w0_valid),
        .m_axis_0_tready(w0_ready)
    );

    core_MVAU_hls_0 compute_0 (
        .ap_clk(ap_clk),
        .ap_rst_n(ap_rst_n),

        .in0_V_TDATA(a0_data),
        .in0_V_TVALID(a0_valid),
        .in0_V_TREADY(a0_ready),

        .in1_V_TDATA(w0_data),
        .in1_V_TVALID(w0_valid),
        .in1_V_TREADY(w0_ready),

        .out0_V_TDATA(y0_data),
        .out0_V_TVALID(y0_valid),
        .out0_V_TREADY(y0_ready)
    );

    wire [31:0] a1_data;
    wire a1_valid, a1_ready;

    wire [31:0] w1_data;
    wire w1_valid, w1_ready;

    wire [7:0] y1_data;
    wire y1_valid, y1_ready;

    finn_stream_packer #(
        .IN_BITS(2),
        .OUT_BITS(32)
    ) packer_1 (
        .clk(ap_clk),
        .rst_n(ap_rst_n),

        .s_data(y0_data[1:0]),
        .s_valid(y0_valid),
        .s_ready(y0_ready),

        .m_data(a1_data),
        .m_valid(a1_valid),
        .m_ready(a1_ready)
    );

    MVAU_hls_1_memstream_wrapper #(
        .INIT_FILE("B:/Documents/Github/AHE_WS26_TEAM_A4/Project/FINN/hardware/windows_rtl/MVAU_hls_1/memblock.dat")
    ) weights_1 (
        .ap_clk(ap_clk),
        .ap_clk2x(ap_clk),
        .ap_rst_n(ap_rst_n),

        .s_axilite_AWVALID(1'b0),
        .s_axilite_AWPROT('0),
        .s_axilite_AWADDR('0),
        .s_axilite_WVALID(1'b0),
        .s_axilite_WDATA('0),
        .s_axilite_WSTRB('0),
        .s_axilite_BREADY(1'b0),
        .s_axilite_ARVALID(1'b0),
        .s_axilite_ARPROT('0),
        .s_axilite_ARADDR('0),
        .s_axilite_RREADY(1'b0),

        .s_axis_0_tvalid(1'b0),
        .s_axis_0_tdata('0),

        .m_axis_0_tdata(w1_data),
        .m_axis_0_tvalid(w1_valid),
        .m_axis_0_tready(w1_ready)
    );

    core_MVAU_hls_1 compute_1 (
        .ap_clk(ap_clk),
        .ap_rst_n(ap_rst_n),

        .in0_V_TDATA(a1_data),
        .in0_V_TVALID(a1_valid),
        .in0_V_TREADY(a1_ready),

        .in1_V_TDATA(w1_data),
        .in1_V_TVALID(w1_valid),
        .in1_V_TREADY(w1_ready),

        .out0_V_TDATA(y1_data),
        .out0_V_TVALID(y1_valid),
        .out0_V_TREADY(y1_ready)
    );

    wire [31:0] a2_data;
    wire a2_valid, a2_ready;

    wire [31:0] w2_data;
    wire w2_valid, w2_ready;

    wire [7:0] y2_data;
    wire y2_valid, y2_ready;

    finn_stream_packer #(
        .IN_BITS(2),
        .OUT_BITS(32)
    ) packer_2 (
        .clk(ap_clk),
        .rst_n(ap_rst_n),

        .s_data(y1_data[1:0]),
        .s_valid(y1_valid),
        .s_ready(y1_ready),

        .m_data(a2_data),
        .m_valid(a2_valid),
        .m_ready(a2_ready)
    );

    MVAU_hls_2_memstream_wrapper #(
        .INIT_FILE("B:/Documents/Github/AHE_WS26_TEAM_A4/Project/FINN/hardware/windows_rtl/MVAU_hls_2/memblock.dat")
    ) weights_2 (
        .ap_clk(ap_clk),
        .ap_clk2x(ap_clk),
        .ap_rst_n(ap_rst_n),

        .s_axilite_AWVALID(1'b0),
        .s_axilite_AWPROT('0),
        .s_axilite_AWADDR('0),
        .s_axilite_WVALID(1'b0),
        .s_axilite_WDATA('0),
        .s_axilite_WSTRB('0),
        .s_axilite_BREADY(1'b0),
        .s_axilite_ARVALID(1'b0),
        .s_axilite_ARPROT('0),
        .s_axilite_ARADDR('0),
        .s_axilite_RREADY(1'b0),

        .s_axis_0_tvalid(1'b0),
        .s_axis_0_tdata('0),

        .m_axis_0_tdata(w2_data),
        .m_axis_0_tvalid(w2_valid),
        .m_axis_0_tready(w2_ready)
    );

    core_MVAU_hls_2 compute_2 (
        .ap_clk(ap_clk),
        .ap_rst_n(ap_rst_n),

        .in0_V_TDATA(a2_data),
        .in0_V_TVALID(a2_valid),
        .in0_V_TREADY(a2_ready),

        .in1_V_TDATA(w2_data),
        .in1_V_TVALID(w2_valid),
        .in1_V_TREADY(w2_ready),

        .out0_V_TDATA(y2_data),
        .out0_V_TVALID(y2_valid),
        .out0_V_TREADY(y2_ready)
    );

    wire [3:0] a3_data;
    wire a3_valid, a3_ready;

    wire [7:0] w3_data;
    wire w3_valid, w3_ready;

    wire [7:0] y3_data;
    wire y3_valid, y3_ready;

    finn_stream_packer #(
        .IN_BITS(2),
        .OUT_BITS(4)
    ) packer_3 (
        .clk(ap_clk),
        .rst_n(ap_rst_n),

        .s_data(y2_data[1:0]),
        .s_valid(y2_valid),
        .s_ready(y2_ready),

        .m_data(a3_data),
        .m_valid(a3_valid),
        .m_ready(a3_ready)
    );

    MVAU_hls_3_memstream_wrapper #(
        .INIT_FILE("B:/Documents/Github/AHE_WS26_TEAM_A4/Project/FINN/hardware/windows_rtl/MVAU_hls_3/memblock.dat")
    ) weights_3 (
        .ap_clk(ap_clk),
        .ap_clk2x(ap_clk),
        .ap_rst_n(ap_rst_n),

        .s_axilite_AWVALID(1'b0),
        .s_axilite_AWPROT('0),
        .s_axilite_AWADDR('0),
        .s_axilite_WVALID(1'b0),
        .s_axilite_WDATA('0),
        .s_axilite_WSTRB('0),
        .s_axilite_BREADY(1'b0),
        .s_axilite_ARVALID(1'b0),
        .s_axilite_ARPROT('0),
        .s_axilite_ARADDR('0),
        .s_axilite_RREADY(1'b0),

        .s_axis_0_tvalid(1'b0),
        .s_axis_0_tdata('0),

        .m_axis_0_tdata(w3_data),
        .m_axis_0_tvalid(w3_valid),
        .m_axis_0_tready(w3_ready)
    );

    core_MVAU_hls_3 compute_3 (
        .ap_clk(ap_clk),
        .ap_rst_n(ap_rst_n),

        .in0_V_TDATA({4'b0000, a3_data}),
        .in0_V_TVALID(a3_valid),
        .in0_V_TREADY(a3_ready),

        .in1_V_TDATA(w3_data),
        .in1_V_TVALID(w3_valid),
        .in1_V_TREADY(w3_ready),

        .out0_V_TDATA(y3_data),
        .out0_V_TVALID(y3_valid),
        .out0_V_TREADY(y3_ready)
    );

    core_LabelSelect_hls_0 classification (
        .ap_clk(ap_clk),
        .ap_rst_n(ap_rst_n),

        .in0_V_TDATA(y3_data),
        .in0_V_TVALID(y3_valid),
        .in0_V_TREADY(y3_ready),

        .out0_V_TDATA(m_axis_tdata),
        .out0_V_TVALID(m_axis_tvalid),
        .out0_V_TREADY(m_axis_tready)
    );

endmodule

