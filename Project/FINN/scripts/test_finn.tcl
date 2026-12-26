set pkg [file normalize \
    [file join [file dirname [info script]] ..]]

# Create independent Vivado project
create_project FINN_Portability_Test \
    [file join [pwd] vivado_project] \
    -part xc7a100tcsg324-1

# Import complete FINN accelerator
source "$pkg/scripts/import_finn.tcl"

set_property top finn_accelerator_top \
    [get_filesets sources_1]

# Verify reference data availability
set verify_root "$pkg/verification"

foreach name {
    mnist_input.hex
    expected_predictions.hex
    true_labels.hex
    finn_mnist_tb.sv.in
} {
    if {![file exists "$verify_root/$name"]} {
        error "Missing verification file: $name"
    }
}

# Generate portable testbench
set fd [open "$verify_root/finn_mnist_tb.sv.in" r]
set tb_text [read $fd]
close $fd

set tb_text [string map \
    [list @FINN_VERIFY_ROOT@ $verify_root] \
    $tb_text]

set generated [file join \
    [get_property DIRECTORY [current_project]] \
    finn_generated]

file mkdir $generated

set tb_file "$generated/finn_mnist_tb.sv"

set fd [open $tb_file w]
puts -nonewline $fd $tb_text
close $fd

# Configure simulation
add_files -fileset sim_1 -norecurse $tb_file

set_property top finn_mnist_tb [get_filesets sim_1]

set_property target_simulator XSim [current_project]

set_property xsim.simulate.runtime \
    {20 ms} [get_filesets sim_1]

update_compile_order -fileset sources_1
update_compile_order -fileset sim_1

puts "STARTING PORTABLE FINN VERIFICATION"

launch_simulation -simset sim_1 -mode behavioral

close_sim
close_project

exit
