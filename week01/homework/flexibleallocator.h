#ifndef _FLEXIBLEALLOCATOR_H_
#define _FLEXIBLEALLOCATOR_H_

#include <cstdlib>
#include <limits>
#include <memory>
#include <new>

template <typename T>
class FlexibleAllocator {
public:

    // 默认构造函数
    FlexibleAllocator() = default;
    // 允许从其他类型的分配器构造（用于rebind）
    template <typename U>
    FlexibleAllocator(const FlexibleAllocator<U>&) {}

    // 分配内存
    T* allocate(size_t n) {
        if (n > max_size()) {
            throw std::bad_alloc();
        }
        void* p = std::malloc(n * sizeof(T));
        if (!p) {
            throw std::bad_alloc();
        }
        return static_cast<T*>(p);
    }

    // 释放内存
    void deallocate(T* p, size_t) noexcept {
        std::free(p);
        p = nullptr;
    }

    // 最大可分配元素数量
    size_t max_size() const noexcept {
        return std::numeric_limits<size_t>::max() / sizeof(T);
    }
};


# endif