#include <cstddef>
#include <cstdint>
#include <algorithm>

const char *simdutf_find_char(const char *start, const char *end, char character) {
    if (start >= end)
        return end;
    
    for (; start < end; ++start) {
        if (*start == character) {
            return start;
        }
    }
    
    return end;
}
