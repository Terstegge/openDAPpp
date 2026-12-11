//////////////////////////////////////////////////////
//   This file is part of openDAP++, a C++ based
//   implementation of the CMSIS DAP protocol.
//   https://github.com/Terstegge/openDAPpp.git
//
//   (c) A. Terstegge (Andreas.Terstegge@gmail.com)
//////////////////////////////////////////////////////
//
#include "DAP_log.h"
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <cstdlib>

DAP_log DAP_log::inst;

void DAP_log::print(const char *file, int line, log_level l, const char *fmt, ...) {
    char *buffer = _buffer;
    char *end    = _buffer + MAX_LINE_LENGTH - 1;
    const char *p;
    // Check the level..
    if (l > DAP_log::_level) return;
    // Add level string
    int n = snprintf(buffer, end - buffer, "%s", _level_str[l]);
    if (n > 0) buffer += (n < end - buffer) ? n : (end - buffer);
    // Add user message
    va_list args;
    va_start(args, fmt);
    for (p = fmt; *p && buffer < end; ++p) {
        if (*p != '%') {
            *buffer++ = *p;
        } else {
            switch (*++p) {
                /* string */
                case 's': {
                    n = snprintf(buffer, end - buffer, "\"%s\"", va_arg(args, char *));
                    break;
                }
                // integer base 10
                case 'd': {
                    n = snprintf(buffer, end - buffer, "%d", va_arg(args, int));
                    break;
                }
                // integer base 16
                case 'x': {
                    n = snprintf(buffer, end - buffer, "%x", va_arg(args, int));
                    break;
                }
                // boolean
                case 'b': {
                    n = snprintf(buffer, end - buffer, "%s", va_arg(args, int) ? "true" : "false");
                    break;
                }
                default: {
                    *buffer++ = *p;
                    n = 0;
                    break;
                }
            }
            if (n > 0) buffer += (n < end - buffer) ? n : (end - buffer);
        }
    }
    va_end(args);
    // Add line and filename
    if (buffer < end) {
        n = snprintf(buffer, end - buffer, " (%s:%d)", file, line);
        if (n > 0) buffer += (n < end - buffer) ? n : (end - buffer);
    }
    *buffer = '\0';
    // Finally print message
    puts(_buffer);
}
