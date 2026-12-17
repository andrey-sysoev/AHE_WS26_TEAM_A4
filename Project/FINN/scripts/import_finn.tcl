# FINN accelerator import script
# Run after opening a Vivado project.

set package_root [file normalize \
    [file join [file dirname [info script]] ..]]

set hw "$package_root/hardware"

set layers {
    LabelSelect_hls_0
    MVAU_hls_0
    MVAU_hls_1
    MVAU_hls_2
    MVAU_hls_3
}

# Register IP repositories
set repos [get_property ip_repo_paths [current_project]]

foreach layer $layers {
    set repo "$hw/ip/$layer"

    if {![file exists "$repo/component.xml"]} {
        error "Missing IP package: $layer"
    }

    lappend repos $repo
}

set_property ip_repo_paths \
    [lsort -unique $repos] [current_project]

update_ip_catalog

# Create all five IP instances
foreach layer $layers {

    set definitions {}

    foreach ipdef [get_ipdefs -all] {

        if {[string equal -nocase \
            [lindex [split $ipdef :] 2] $layer]} {

            lappend definitions $ipdef
        }
    }

    if {[llength $definitions] != 1} {
        error "Expected one IP definition for $layer; found $definitions"
    }

    set module "core_$layer"

    if {[llength [get_ips -quiet $module]] != 0} {
        error "IP instance already exists: $module"
    }

    create_ip \
        -vlnv [lindex $definitions 0] \
        -module_name $module

    generate_target all [get_ips $module]

    puts "IMPORTED IP: $module"
}

# Generate accelerator top with local memory paths
set generated [file join \
    [get_property DIRECTORY [current_project]] \
    finn_generated]

file mkdir $generated

set fd [open \
    "$hw/integration/finn_accelerator_top.sv.in" r]

set source_text [read $fd]
close $fd

set source_text [string map \
    [list @FINN_HW_ROOT@ $hw] $source_text]

set top_file "$generated/finn_accelerator_top.sv"

set fd [open $top_file w]
puts -nonewline $fd $source_text
close $fd

# FINN supporting RTL
set rtl "$hw/libraries/finn-rtllib"

set sources [list \
    "$rtl/axi/hdl/axilite.sv" \
    "$rtl/memstream/hdl/memstream.sv" \
    "$rtl/memstream/hdl/memstream_axi.sv" \
    "$rtl/thresholding/hdl/thresholding.sv" \
    "$rtl/thresholding/hdl/thresholding_axi.sv" \
    "$hw/layers/Thresholding_rtl_0/Thresholding_rtl_0.v" \
    "$hw/integration/finn_stream_packer.sv" \
    $top_file \
]

foreach layer {
    MVAU_hls_0
    MVAU_hls_1
    MVAU_hls_2
    MVAU_hls_3
} {
    lappend sources \
        "$hw/windows_rtl/$layer/${layer}_memstream_wrapper.v"
}

foreach source $sources {
    if {![file exists $source]} {
        error "Missing RTL source: $source"
    }
}

add_files -norecurse $sources

update_compile_order -fileset sources_1

puts "================================"
puts "FINN ACCELERATOR IMPORT COMPLETE"
puts "Top module: finn_accelerator_top"
puts "================================"
