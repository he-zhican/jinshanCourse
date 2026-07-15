#ifndef _KMEMORYPOOL_H_
#define _KMEMORYPOOL_H_

#include "kmemoryblock.h"

const size_t MB = 1024 * 1024; // 1MB = 1024 * 1024 Bytes

class KMemoryPool {
public:
    explicit KMemoryPool(size_t blockSize);
    ~KMemoryPool();
    void* allocate(size_t size);
    void release(void* ptr);
    void destroyPool(); // 销毁内存池
    void showDetail() const;

private:
    const size_t m_memorySize = 10 * MB;  // 内存池的总大小
    size_t m_blockSize;                   // 内存块的大小
    size_t m_currentMemorySize;           // 当前已申请的内存大小（已经向操作系统申请的内存大小，并不是用户已使用的内存大小）
    KMemoryBlock* m_blockStart = nullptr; // 第一个内存块的起始地址
    KMemoryBlock* createBlock(size_t blockSize); // 创建新的内存块
};

#endif // _KMEMORYPOOL_H_
