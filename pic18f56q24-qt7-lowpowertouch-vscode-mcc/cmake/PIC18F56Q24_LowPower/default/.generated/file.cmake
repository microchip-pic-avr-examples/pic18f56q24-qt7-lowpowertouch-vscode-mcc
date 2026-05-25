# The following variables contains the files used by the different stages of the build process.
set(PIC18F56Q24_LowPower_default_default_XC8_FILE_TYPE_assemble)
set_source_files_properties(${PIC18F56Q24_LowPower_default_default_XC8_FILE_TYPE_assemble} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${PIC18F56Q24_LowPower_default_default_XC8_FILE_TYPE_assemble})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(PIC18F56Q24_LowPower_default_default_XC8_FILE_TYPE_assemblePreprocess)
set_source_files_properties(${PIC18F56Q24_LowPower_default_default_XC8_FILE_TYPE_assemblePreprocess} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${PIC18F56Q24_LowPower_default_default_XC8_FILE_TYPE_assemblePreprocess})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(PIC18F56Q24_LowPower_default_default_XC8_FILE_TYPE_compile
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/main.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/adc/src/adc.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/system/src/clock.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/system/src/config_bits.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/system/src/interrupt.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/system/src/mvio/vddio2.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/system/src/pins.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/system/src/system.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/timer/src/tmr2.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/touch/example/touch_example.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/touch/mtouch.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/touch/mtouch_button.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../My_MCC_Config/mcc/mcc_generated_files/touch/mtouch_sensor.c")
set_source_files_properties(${PIC18F56Q24_LowPower_default_default_XC8_FILE_TYPE_compile} PROPERTIES LANGUAGE C)
set(PIC18F56Q24_LowPower_default_default_XC8_FILE_TYPE_link)
set(PIC18F56Q24_LowPower_default_image_name "default.elf")
set(PIC18F56Q24_LowPower_default_image_base_name "default")

# The output directory of the final image.
set(PIC18F56Q24_LowPower_default_output_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../out/PIC18F56Q24_LowPower")

# The full path to the final image.
set(PIC18F56Q24_LowPower_default_full_path_to_image ${PIC18F56Q24_LowPower_default_output_dir}/${PIC18F56Q24_LowPower_default_image_name})

# Potential output file extensions
set(output_extensions
    .hex
    .hxl
    .mum
    .o
    .sdb
    .sym
    .cmf)
list(TRANSFORM output_extensions PREPEND "${PIC18F56Q24_LowPower_default_output_dir}/${PIC18F56Q24_LowPower_default_image_base_name}")
