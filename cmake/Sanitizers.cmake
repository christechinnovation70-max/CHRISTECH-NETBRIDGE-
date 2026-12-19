# Optional AddressSanitizer + UndefinedBehaviorSanitizer instrumentation
# for native unit tests. Disabled by default; enabled in CI.
# Requires a host (non-Android) build.

function(netbridge_enable_sanitizers target)
    if(NOT NETBRIDGE_ENABLE_SANITIZERS)
        return()
    endif()
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        message(WARNING "Sanitizers requested but compiler is ${CMAKE_CXX_COMPILER_ID}; skipping")
        return()
    endif()
    target_compile_options(${target} PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -fno-sanitize-recover=all
    )
    target_link_options(${target} PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )
endfunction()
