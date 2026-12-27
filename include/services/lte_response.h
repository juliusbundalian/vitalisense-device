#pragma once
#include <stdio.h>

inline bool registered(const char *line) {
    int mode, state, end = 0;
    if (sscanf(line, "+CEREG: %d,%d%n", &mode, &state, &end) != 2) return false;
    return (line[end] == '\0' || line[end] == ',') && (state == 1 || state == 5);
}

inline bool reachable(const char *line) {
    int method, status, bytes, end = 0;
    return sscanf(line, "+HTTPACTION: %d,%d,%d%n", &method, &status, &bytes, &end) == 3 &&
           line[end] == '\0' && method == 0 && status == 204 && bytes == 0;
}
