#pragma once

#include <map>
#include <mutex>
#include <sstream>
#include <iostream>
#include <fstream>
#include <string>
#include <utility>
#include <vector>
#include <bitset>

#include "base_macros.h"
#include "i_log.h"
#include "node_time.h"
#define PROJECT_SOURCE_DIR "@PROJECT_SOURCE_DIR@"
namespace base {

class ConfigManager {
  public:
    ~ConfigManager() = default;

    // thread-safe interface.
    bool Init();

    // thread-safe interface.
    bool Reset();

    void ParseSenceInfo();

    void parseKeyValue(const std::string& line, std::string& key, std::string& value);

    const std::string &work_root() const { return work_root_; }

    void set_work_root(const std::string &work_root) { work_root_ = work_root; }


  private:
    std::string work_root_;  // ConfigManager work root dir.

    DECLARE_SINGLETON(ConfigManager)
};

std::string GetAbsolutePath(const std::string &prefix,
                            const std::string &relative_path);

bool SpecifiedPathCheck(const char* path, const std::string &relative_path) ;

void ReadFileLists(const std::string& dir_path, std::vector<std::string>& out_filelsits,std::string type);

} // namespace base
