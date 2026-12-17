# ==============================================================
# Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2025.1 (64-bit)
# Tool Version Limit: 2025.05
# Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
# Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
# 
# ==============================================================
source -notrace "C:/Xilinx/2025.1/Vitis/common/scripts/ipxhls.tcl"
set ip_out_dir "C:/Users/Public/W2A2_200k_hardware_sources/layers/LabelSelect_hls_0/project_LabelSelect_hls_0/sol1/impl/ip"
set data_file "C:/Users/Public/W2A2_200k_hardware_sources/layers/LabelSelect_hls_0/project_LabelSelect_hls_0/sol1/sol1_data.json"
set src_dir [file dir $data_file]
set ip_types {vitis sysgen}
set ippack_opts_dict {}
if { [catch {::ipx::utils::package_hls_ip $ip_out_dir $data_file $ip_types $src_dir $ippack_opts_dict} res] } {
  puts "Caught error:\n$::errorInfo"
  error $res
}
