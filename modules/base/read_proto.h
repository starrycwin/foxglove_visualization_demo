#pragma once

#include <fstream>
#include <iostream>

#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/io/zero_copy_stream_impl.h"
#include "google/protobuf/text_format.h"

#include "base_macros.h"

namespace base {

template <typename Parameter>
bool readBinaryProto(Parameter* net, const char* file, size_t bufSize) {
  CHECK_NULL_RET_VAL(net, false)
  CHECK_NULL_RET_VAL(file, false)
  using namespace google::protobuf::io;

  std::ifstream stream(file, std::ios::in | std::ios::binary);
  if (!stream) {
    std::cout << "Could not open file " << std::string(file) << std::endl;
    return false;
  }

  IstreamInputStream rawInput(&stream);
  CodedInputStream codedInput(&rawInput);
  codedInput.SetTotalBytesLimit(int(bufSize), -1);

  bool ok = net->ParseFromCodedStream(&codedInput);
  stream.close();

  if (!ok) {
    std::cout << "Could not parse binary file " << std::string(file)
              << std::endl;
    return false;
  }

  return ok;
}

template <typename Parameter>
bool readTextProto(Parameter* net, const char* file) {
  CHECK_NULL_RET_VAL(net, false)
  CHECK_NULL_RET_VAL(file, false)
  using namespace google::protobuf::io;

  std::ifstream stream(file, std::ios::in);
  if (!stream) {
    std::cout << "Could not open file " << std::string(file) << std::endl;
    return false;
  }

  IstreamInputStream input(&stream);
  bool ok = google::protobuf::TextFormat::Parse(&input, net);
  stream.close();
  std::cout << "Successful: " << std::string(file) << std::endl;
  return ok;
}

} // namespace base