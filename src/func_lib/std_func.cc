#include "std_func.h"

std::string& add_std_func_string(std::string&& lhs, const std::string& rhs) {
  lhs += rhs;
  return lhs;
}

int32_t add_std_func_int32(const int32_t& lhs, const int32_t& rhs) {
  return lhs + rhs;
}