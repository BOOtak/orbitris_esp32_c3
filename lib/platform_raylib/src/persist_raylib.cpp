#include "platform/persist.h"

#include <fstream>

bool load_blob(const char *key_name, char *out, size_t size) {
  auto filepath = std::string(key_name) + ".dat";
  std::ifstream in(filepath, std::ios::in | std::ios::binary);
  if (!in.good()) {
    return false;
  }

  in.read(out, size);
  if (in.gcount() != size) {
    return false;
  }

  return true;
}

bool persist_blob(const char *key_name, const char *blob, size_t size) {
  auto filepath = std::string(key_name) + ".dat";
  std::ofstream out(filepath, std::ios::out | std::ios::binary | std::ios::trunc);
  if (!out.good()) {
    return false;
  }

  out.write(blob, size);

  return true;
}
