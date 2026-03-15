
#ifndef TOOLS_OBJECT_TYPES_H_
#define TOOLS_OBJECT_TYPES_H_

#include <set>
#include <vector>
#include <opencv2/core.hpp>
#include <deque>

namespace common
{

template <typename T>
class FixedSizeQueue
{
public:
    FixedSizeQueue(size_t maxSize) : maxSize(maxSize) {}

    void push(const T &value)
    {
        if (queue.size() == maxSize)
        {
            queue.pop_front(); // 如果队列已满，移除最老的元素
        }
        queue.push_back(value);
    }

    const T front() const
    {
        return queue.front();
    }

    void pop()
    {
        queue.pop_front();
    }

    bool empty()
    {
        queue.empty();
    }

    size_t size() const
    {
        return queue.size();
    }

    T at(int i) const {
        return queue[i];
    }
    

private:
    std::deque<T> queue;
    size_t maxSize;
};

} // namespace common

#endif // SRC_UTILS_CLOUD_H_