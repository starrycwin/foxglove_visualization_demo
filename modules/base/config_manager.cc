#include "config_manager.h"

#include <cassert>
#include <iostream>
#include <string>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <cstring>
#include <limits.h>
#include <algorithm>

namespace base {

inline std::string GetEnv(const std::string &var_name,
                          const std::string &default_value = "") {
  const char *var = std::getenv(var_name.c_str());
  if (var == nullptr) {
    std::cout << "Environment variable [" << var_name
              << "] not set, fallback to " << default_value << std::endl;
    return default_value;
  }
  return std::string(var);
}

ConfigManager::ConfigManager() {
  // TODO:macro definition
  work_root_ = WORK_ROOT_PATH;

  char temp[PATH_MAX];
  bool dir_valid = false;
  if (getcwd(temp, sizeof(temp)) != NULL) {
    if (access(work_root_.c_str(), F_OK) == 0) {
      if (SpecifiedPathCheck(work_root_.c_str(), "config") && SpecifiedPathCheck(work_root_.c_str(), "scripts")) {
        dir_valid = true;
      }
      
    }
  }

  if (getcwd(temp, sizeof(temp)) != NULL) {
    while (true) {
        if (SpecifiedPathCheck(temp, "config") 
            && SpecifiedPathCheck(temp, "scripts")) {
          std::string current_path(temp);
          work_root_ = current_path;
          dir_valid = true;
          break;
        }

        if (strcmp(temp, "/") == 0) {
            break;
        }
        if (chdir("..") != 0) {
          break;
        }
        if (getcwd(temp, sizeof(temp)) == nullptr) {
          break;
        }
    }
    common::Log_I("Running Path: %s", work_root_.c_str());
  }

  if (dir_valid == false) {
    common::Log_E("Running Path Failed: %s", work_root_.c_str());
  }
  // For start at arbitrary path
  if (work_root_.empty()) {
    work_root_ = PROJECT_SOURCE_DIR;
  }
}

bool ConfigManager::Init() { return true; }

bool ConfigManager::Reset() { return true; }

std::string GetAbsolutePath(const std::string &prefix,
                            const std::string &relative_path) {
  if (relative_path.empty()) {
    return prefix;
  }
  // If prefix is empty or relative_path is already absolute.
  if (prefix.empty() && relative_path.front() == '/') {
    return relative_path;
  }

  if (prefix.back() == '/') {
    return prefix + relative_path;
  }
  return prefix + "/" + relative_path;
}

bool SpecifiedPathCheck(const char* path, const std::string &relative_path) {
    DIR* dir = opendir(path);
    if (dir == nullptr) {
        return false;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        if (entry->d_type == DT_DIR && strcmp(entry->d_name, relative_path.c_str()) == 0) {
            closedir(dir);
            return true;
        }
    }

    closedir(dir);
    return false;
}

void ReadFileLists(const std::string& dir_path, std::vector<std::string>& out_filelsits,std::string type)
{
    struct dirent *ptr;
    DIR *dir;
    dir = opendir(dir_path.c_str());
    if (dir == nullptr) {
      common::Log_E("Please Check Data Folder: %s ", dir_path.c_str());
      return;
    }
    out_filelsits.clear();
    while ((ptr = readdir(dir)) != NULL){
        std::string tmp_file = ptr->d_name;
        //std::cout << tmp_file <<endl;
        if (tmp_file[0] == '.') continue;
        if (type.size() <= 0){
            out_filelsits.push_back(ptr->d_name);
        }else{
            if (tmp_file.size() < type.size())continue;
            std::string tmp_cut_type = tmp_file.substr(tmp_file.size() - type.size(),type.size());
            if (tmp_cut_type == type){
                out_filelsits.push_back(ptr->d_name);
            }
        }
    }
    std::sort(out_filelsits.begin(), out_filelsits.end(), [](const std::string& a, const std::string& b) {return a < b; });
}

void ConfigManager::parseKeyValue(const std::string& line, std::string& key, std::string& value) {
    size_t pos = line.find(":");
    if (pos != std::string::npos) {
        key = line.substr(0, pos);
        value = line.substr(pos + 2); // 加 2 是为了跳过冒号和空格
    }
}

}  // namespace base
