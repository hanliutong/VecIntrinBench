#include <cstddef>
#include <cstdint>

enum error_code {
  SUCCESS = 0,
  TOO_LARGE = 5,
  SURROGATE = 6,
};

struct result {
  error_code error;
  size_t count;
  
  result(error_code err, size_t pos) : error(err), count(pos) {}
};

result simdutf_validate_utf32_with_errors(const char32_t *data, size_t len) {
  size_t pos = 0;
  for (; pos < len; pos++) {
    uint32_t word = reinterpret_cast<const uint32_t *>(data)[pos];
    if (word > 0x10FFFF) {
      return result(error_code::TOO_LARGE, pos);
    }
    if (word >= 0xD800 && word <= 0xDFFF) {
      return result(error_code::SURROGATE, pos);
    }
  }
  return result(error_code::SUCCESS, pos);
}
