open_project -reset mnist_axi_prj
set_top mnist_axi
add_files mnist_axi.cpp -cflags "-std=c++0x -Ifirmware"
add_files firmware/myproject.cpp -cflags "-std=c++0x"
open_solution -reset solution1
catch {config_array_partition -maximum_size 4096}
config_compile -name_max_length 80
set_part xc7a100tcsg324-1
create_clock -period 8 -name default
set_clock_uncertainty 12.5% default
csynth_design
export_design -format ip_catalog -description "hls4ml MNIST 784-16-10, AXI4-Lite, RF196" -vendor hshl -library ahe -version 1.1
exit
