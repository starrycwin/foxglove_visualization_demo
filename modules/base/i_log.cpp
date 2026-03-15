#include "i_log.h"

#include <stdarg.h>
#define MAXLEN 1024 * 4

namespace common {

Log *Log::_instance = NULL;

Log *Log::GetInstance() {
  if (!_instance) {
    _instance = new Log();
    _instance->SetLevel();
  }
  return _instance;
}

inline int GetlogStatus(const std::string &var_name,
                          const std::string &default_value = "") {
  const char *var = std::getenv(var_name.c_str());
  int level = 0;
  if (var == nullptr) {
    std::cout << "Environment variable [" << var_name
              << "] not set, fallback to " << default_value << std::endl;
    return level;
  }
  level = std::stoi(std::string(var));
  return level;
}

void Log::SetLevel() {
    vis_log_level = GetlogStatus("VIZ_LOG_LEVEL");
    // VIZ_LOG_LEVEL: 0 no print log
    // VIZ_LOG_LEVEL: 1 only print error level
    // VIZ_LOG_LEVEL: 2 print error and warning
    // VIZ_LOG_LEVEL: 3 print error, warning and infos
    // VIZ_LOG_LEVEL: 4 print all message
}

void Log::Log_Gen(LOG_LEVEL level, const char *filename, const char *func,
                  int lineNum, const char *format, ...) {
  if (vis_log_level < level) {
    return;
  }
  std::string loglevelstr = "";
  if (level == LOG_ERROR) {
    loglevelstr = "ERROR";
  } else if (level == LOG_WARN) {
    loglevelstr = "WARNING";
  } else if (level == LOG_INFO) {
    loglevelstr = "INFO";
  } else if (level == LOG_DEBUG) {
    loglevelstr = "DEBUG";
  }
  char buffer[MAXLEN] = {0};
  va_list valst;
  va_start(valst, format);
  if (format) {
    int len = vsnprintf(buffer, MAXLEN, format, valst);
    printf("[%s] %s|%s() (%d) :%s\n", loglevelstr.c_str(), filename, func,
           lineNum, buffer);
  }
  va_end(valst);
}
} // namespace common
