#pragma once

bool load_blob(const char *key_name, char *out, size_t size);

template<typename T>
bool load_blob(const char *key_name, T &out) {
  return load_blob(key_name, reinterpret_cast<char*>(&out), sizeof(T));
}

bool persist_blob(const char *key_name, const char *blob, size_t size);

template<typename T>
bool persist_blob(const char *key_name, const T &blob) {
  return persist_blob(key_name, reinterpret_cast<const char*>(&blob), sizeof(T));
}
