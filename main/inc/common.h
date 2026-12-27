/**
 * @file common.h
 * @brief Debug logging helpers used across the codebase.
 */
#ifndef COMMON_H
#    define COMMON_H
// NOLINTBEGIN(cert-*)
#    ifdef __STDC_LIB_EXT1__
#        define __STDC_WANT_LIB_EXT1__ 1
#    endif

#    include <errno.h>
#    include <inttypes.h>
#    include <stdio.h>
#    include <string.h>

#    define STR(X) #X

enum status_codes
{
    ERROR = (-1),
    SUCCESS,
    FAILURE,
};

#    ifndef NDEBUG

/**
 * @brief Print a formatted error message with source location.
 *
 * @param str The expression or function call that failed.
 */
#        ifdef __STDC_LIB_EXT1__
#            define ERRORPRINTF(str)                   \
                fprintf_s(stderr,                      \
                          "%s:%s:%d: Failed %s; %s\n", \
                          __FILE__,                    \
                          __func__,                    \
                          __LINE__,                    \
                          STR(str),                    \
                          strerror(errno))
#        else
// NOLINTBEGIN(clang-analyzer-security.insecureAPI.*)
#            define ERRORPRINTF(str)                 \
                fprintf(stderr,                      \
                        "%s:%s:%d: Failed %s; %s\n", \
                        __FILE__,                    \
                        __func__,                    \
                        __LINE__,                    \
                        STR(str),                    \
                        strerror(errno))
// NOLINTEND(clang-analyzer-security.insecureAPI.*)
#        endif

/**
 * @brief Print a formatted debug message with source location.
 *
 * @param fmt Format string for the debug output.
 * @param ... Format arguments.
 */
#        define DEBUGPRINTF(fmt, ...)      \
            printf("%s:%s:%d: " fmt " \n", \
                   __FILE__,               \
                   __func__,               \
                   __LINE__,               \
                   ##__VA_ARGS__)
#    else
#        define ERRORPRINTF(fmt)
#        define DEBUGPRINTF(fmt, ...)
#    endif
//  NOLINTEND(cert-*): The cost of overhead for troubleshooting failed
//  print messages is not something we want to pay
#endif

// EOF
