#pragma once

#include <iostream>
#include <memory>
#include <mutex>
#include <type_traits>
#include <utility>

#define FN_NAME __func__

#define CHECK_NULL_RET_NULL(ptr)                                      \
  if ((ptr) == nullptr) {                                             \
    std::cout << "Error: input " << #ptr << " is NULL in " << FN_NAME \
              << std::endl;                                           \
    return nullptr;                                                   \
  }

#define CHECK_NULL_RET_VAL(ptr, val)                                  \
  if ((ptr) == nullptr) {                                             \
    std::cout << "Error: input " << #ptr << " is NULL in " << FN_NAME \
              << std::endl;                                           \
    return val;                                                       \
  }

#define DISALLOW_COPY_AND_ASSIGN(classname) \
  classname(const classname &) = delete;    \
  classname &operator=(const classname &) = delete;

#define DECLARE_SINGLETON(classname)                                      \
  public:                                                                  \
    static classname *Instance(bool create_if_needed = true) {              \
      static classname *instance = nullptr;                                 \
      if (!instance && create_if_needed) {                                  \
        static std::once_flag flag;                                         \
        std::call_once(flag,                                                \
                      [&] { instance = new (std::nothrow) classname(); }); \
      }                                                                     \
      return instance;                                                      \
    }                                                                       \
                                                                            \
  private:                                                                 \
    classname();                                                            \
    DISALLOW_COPY_AND_ASSIGN(classname)

template <typename T, typename... Ts>
std::unique_ptr<T> make_unique(Ts &&... params) {
  return std::unique_ptr<T>(new T(std::forward<Ts>(params)...));
}
