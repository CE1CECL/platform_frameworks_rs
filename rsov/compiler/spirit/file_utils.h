#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <fstream>
#include <iostream>
#include <memory>
#include <vector>

namespace android {
namespace spirit {

template <typename T> std::vector<T> readFile(const char *filename) {
  std::ifstream ifs;
  std::filebuf *fb = ifs.rdbuf();
  fb->open(filename, std::ios::in);

  if (!fb->is_open()) {
    std::cerr << "failed opening " << filename << std::endl;
    return std::vector<T>();
  }

  ifs.seekg(0, ifs.end);
  int length = ifs.tellg();
  ifs.seekg(0, ifs.beg);

  std::vector<T> ret(length / sizeof(T));

  ifs.read((char *)ret.data(), length);

  fb->close();

  return ret;
}

template <typename T>
void writeFile(const char* filename, const std::vector<T> &data) {
  std::ofstream ofs(filename, std::ios::out);

  ofs.write(reinterpret_cast<const char*>(data.data()), sizeof(T) * data.size());
}

} // namespace spirit
} // namespace android

#endif // FILE_UTILS_H
