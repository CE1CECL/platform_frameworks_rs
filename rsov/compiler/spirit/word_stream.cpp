#include "word_stream.h"

#include "entity.h"
#include "file_utils.h"
#include "word_stream_impl.h"
 
namespace android {
namespace spirit {

InputWordStream *InputWordStream::Create() {
  return new WordStreamImpl();
}

InputWordStream *InputWordStream::Create(std::vector<uint32_t> &&words) {
  return new WordStreamImpl(words);
}

InputWordStream *InputWordStream::Create(const std::vector<uint32_t> &words) {
  return new WordStreamImpl(words);
}

InputWordStream *InputWordStream::Create(const std::vector<uint8_t> &bytes) {
  std::vector<uint32_t> words((uint32_t*)bytes.data(),
                              (uint32_t*)(bytes.data() + bytes.size()));
  return InputWordStream::Create(words);
}

InputWordStream *InputWordStream::Create(const char* filePath) {
  return InputWordStream::Create(readFile<uint32_t>(filePath));
}

OutputWordStream *OutputWordStream::Create() {
  return new WordStreamImpl();
}

WordStream *WordStream::Create() {
  return new WordStreamImpl();
}

WordStream *WordStream::Create(const std::vector<uint32_t> &words) {
  return new WordStreamImpl(words);
}

} // namespace spirit
} // namespace android

