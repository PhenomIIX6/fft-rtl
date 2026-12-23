module top #(
    parameter N = 512,

    parameter WIDTH = 16,
    parameter INTEGER_WIDTH = 2,

    parameter ROUND = 1,
    // parameter SCALE_IN = 1,
    parameter RADIX_OUT_SCALE = 1,
    parameter SATURATION = 1,

    parameter SAMPLE_WIDTH = 2*WIDTH,
    parameter MAX_SAMPLE_WIDTH = 128,
    parameter ADDRSIZE = $clog2(N)
) (
    input  logic clk,
    input  logic arst_n,

    // AXIS SLAVE
    input  logic [MAX_SAMPLE_WIDTH-1:0] s_tdata,
    input  logic s_tvalid,
    output logic s_tready,

    // AXIS MASTER
    output logic [MAX_SAMPLE_WIDTH-1:0] m_tdata,
    output logic m_tvalid,
    input  logic m_tready,

    // RADIX RAM WRITE INTERFACE
    output logic [ADDRSIZE-1:0] radix_write_left_addr,
    output logic [MAX_SAMPLE_WIDTH-1:0] radix_write_left_data,
    output logic radix_write_left_en,

    output logic [ADDRSIZE-1:0] radix_write_right_addr,
    output logic [MAX_SAMPLE_WIDTH-1:0] radix_write_right_data,
    output logic radix_write_right_en,

    // RADIX WRITE STAGE METADATA
    output logic [ADDRSIZE-1:0] radix_stage_r,
    output logic [ADDRSIZE-1:0] radix_stage_offset,
    output logic [ADDRSIZE-1:0] radix_stage_subarray,
    output logic radix_stage_last
);

    logic [SAMPLE_WIDTH-1:0] fft_s_tdata;
    logic [SAMPLE_WIDTH-1:0] fft_m_tdata;

    assign fft_s_tdata = s_tdata[SAMPLE_WIDTH-1:0];

    always_comb begin
        m_tdata = '0;
        m_tdata[SAMPLE_WIDTH-1:0] = fft_m_tdata;

        radix_write_left_data = '0;
        radix_write_left_data[SAMPLE_WIDTH-1:0] =
            fft_inst.radix_ram1_wr_data_0;

        radix_write_right_data = '0;
        radix_write_right_data[SAMPLE_WIDTH-1:0] =
            fft_inst.radix_ram1_wr_data_1;
    end

    fft #(
        .N(N),
        .WIDTH(WIDTH),
        .INTEGER_WIDTH(INTEGER_WIDTH),
        .ROUND(ROUND),
        .RADIX_OUT_SCALE(RADIX_OUT_SCALE),
        .SATURATION(SATURATION),
        .SAMPLE_WIDTH(SAMPLE_WIDTH),
        .ADDRSIZE(ADDRSIZE)
    ) fft_inst (
        .clk(clk),
        .arst_n(arst_n),

        // AXIS SLAVE
        .s_tdata(fft_s_tdata),
        .s_tvalid(s_tvalid),
        .s_tready(s_tready),

        // AXIS MASTER
        .m_tdata(fft_m_tdata),
        .m_tvalid(m_tvalid),
        .m_tready(m_tready)
    );

    // RADIX RAM WRITE SIGNALS
    assign radix_write_left_addr  = fft_inst.radix_ram1_addr_0;
    assign radix_write_left_en    = fft_inst.radix_ram1_wr_en_0;

    assign radix_write_right_addr = fft_inst.radix_ram1_addr_1;
    assign radix_write_right_en   = fft_inst.radix_ram1_wr_en_1;

    // RADIX WRITE STAGE METADATA
    assign radix_stage_r =
        fft_inst.radix2_inst.stage3_common.r;
    assign radix_stage_offset =
        fft_inst.radix2_inst.stage3_common.offset;
    assign radix_stage_subarray =
        fft_inst.radix2_inst.stage3_common.subarray;
    assign radix_stage_last =
        fft_inst.radix2_inst.stage3_common.last;

endmodule
