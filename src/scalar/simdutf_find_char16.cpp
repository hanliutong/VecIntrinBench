#include <cstddef>
#include <cstdint>
#include <algorithm>

const char16_t *simdutf_find_char16(const char16_t *start, const char16_t *end, char16_t character) {
    if (start >= end)
        return end;
    
    for (; start < end; ++start) {
        if (*start == character) {
            return start;
        }
    }
    
    return end;
}
