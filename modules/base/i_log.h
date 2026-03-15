#pragma once
#include <iostream>
namespace common {

enum LOG_LEVEL { LOG_ERROR = 1, LOG_WARN, LOG_INFO, LOG_DEBUG };

#define Log_D(format, ...)                                                     \
  Log::GetInstance()->Log_Gen(common::LOG_LEVEL::LOG_DEBUG, __FILE__, __FUNCTION__, __LINE__,     \
                              format, ##__VA_ARGS__);
#define Log_I(format, ...)                                                     \
  Log::GetInstance()->Log_Gen(common::LOG_LEVEL::LOG_INFO, __FILE__, __FUNCTION__, __LINE__,      \
                              format, ##__VA_ARGS__);
#define Log_W(format, ...)                                                     \
  Log::GetInstance()->Log_Gen(common::LOG_LEVEL::LOG_WARN, __FILE__, __FUNCTION__, __LINE__,      \
                              format, ##__VA_ARGS__);
#define Log_E(format, ...)                                                     \
  Log::GetInstance()->Log_Gen(common::LOG_LEVEL::LOG_ERROR, __FILE__, __FUNCTION__, __LINE__,     \
                              format, ##__VA_ARGS__);

// 日志等级


// 日志类
class Log {
protected:
  Log(){};
  ~Log(){};

public:
  static Log *GetInstance();
  void Log_Gen(LOG_LEVEL loglevel, const char *filename, const char *func,
               int lineNum, const char *format, ...);
  void SetLevel();

protected:
  static Log *_instance;
  int vis_log_level = 0;
};

} // namespace common

