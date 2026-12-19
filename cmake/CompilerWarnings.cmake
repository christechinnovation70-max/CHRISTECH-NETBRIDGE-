# Centralised warning flags for all native targets.
# Used by every CMake target in this repository for consistent diagnostics.

function(netbridge_enable_warnings target)
    set(_msvc_warnings /W4 /permissive- /utf-8)
    set(_gcc_clang_warnings
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wunused
        -Woverloaded-virtual
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
    )

    if(MSVC)
        target_compile_options(${target} PRIVATE ${_msvc_warnings})
    else()
        target_compile_options(${target} PRIVATE ${_gcc_clang_warnings})
        if(NETBRIDGE_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()
