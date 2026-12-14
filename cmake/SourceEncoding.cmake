if(MSVC OR CMAKE_CUDA_SIMULATE_ID STREQUAL "MSVC")
    add_compile_options(
        $<$<COMPILE_LANGUAGE:CXX>:/utf-8>
        $<$<COMPILE_LANG_AND_ID:CUDA,NVIDIA>:-Xcompiler=/utf-8>
    )
endif()
