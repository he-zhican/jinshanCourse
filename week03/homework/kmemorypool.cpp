#include "kmemorypool.h"
#include <iostream>
#include <malloc.h>
#include <stdexcept>

KMemoryPool::KMemoryPool(size_t blockSize = 2 * MB) : m_blockSize(blockSize), m_currentMemorySize(0), m_blockStart(nullptr) {
    m_blockStart = new KMemoryBlock(m_blockSize);
    m_currentMemorySize = m_blockSize;
}

KMemoryPool::~KMemoryPool() {
    destroyPool();
}

// 用户请求分配内存时调用
void* KMemoryPool::allocate(size_t size) {
    // 1. 申请大块内存，请求的内存大于一块block的大小（内存块的大小为用户申请的size）
    if (size > m_blockSize) {
        // 如果当前内存池的大小不足以容纳新的内存块，抛出异常
        if (size > (m_memorySize - m_currentMemorySize))
            throw std::bad_alloc();

        KMemoryBlock* newBlock = createBlock(size);
        return newBlock->allocate(size);
    }
    // 2. 申请小块内存，直接在block中分配
    else {
        KMemoryBlock* currentBlock = m_blockStart;
        // 循环遍历所有内存块，尝试在每个块中分配内存
        while (currentBlock != nullptr) {
            void* addres = currentBlock->allocate(size);
            if (addres != nullptr)
                return addres;

            currentBlock = currentBlock->getNextBlock();
        }
        // 所有内存块皆分配失败，需要创建新的内存块进行分配
        if (m_blockSize > (m_memorySize - m_currentMemorySize))
            throw std::bad_alloc();

        return createBlock(m_blockSize)->allocate(size);
    }
}

void KMemoryPool::release(void* ptr) {
    if (ptr == nullptr) {
        throw std::invalid_argument("Pointer to release is null.");
    }
    KMemoryBlock* currentBlock = m_blockStart;
    KMemoryBlock* prevBlock = nullptr;
    // 遍历所有内存块，找到包含ptr的块进行释放
    while (currentBlock != nullptr) {
        if (currentBlock->isInBlock(ptr)) {
            currentBlock->release(ptr);
            // 如果当前块释放后为空，且当前块不是首块，则回收当前块
            if(currentBlock->isEmpty() && prevBlock !=nullptr) {
                prevBlock->setNextBlock(currentBlock->getNextBlock());
                m_currentMemorySize -= currentBlock->getBlockSize();
                delete currentBlock;
            }
            return;
        }
        prevBlock = currentBlock;
        currentBlock = currentBlock->getNextBlock();
    }
    // 如果没有找到包含ptr的块，抛出异常
    throw std::invalid_argument("Pointer to release is not found.");
}

KMemoryBlock* KMemoryPool::createBlock(size_t blockSize) {
    KMemoryBlock* newBlock = new KMemoryBlock(blockSize); // 创建新的内存块
    m_currentMemorySize += blockSize;

    if (m_blockStart == nullptr) { // 如果内存池中没有起始块，直接返回新创建的块
        m_blockStart = newBlock;
        return newBlock;
    }

    KMemoryBlock* currentBlock = m_blockStart;
    while (currentBlock->getNextBlock() != nullptr) // 循环找到最后一个块
        currentBlock = currentBlock->getNextBlock();

    currentBlock->setNextBlock(newBlock);
    return newBlock;
}

void KMemoryPool::destroyPool() {
    KMemoryBlock* currentBlock = m_blockStart;
    while (currentBlock != nullptr) {
        KMemoryBlock* nextBlock = currentBlock->getNextBlock();
        delete currentBlock; // 释放当前块
        currentBlock = nextBlock; // 移动到下一个块
    }
    m_blockStart = nullptr; // 重置内存池
    m_currentMemorySize = 0;
}

void KMemoryPool::showDetail() const {
        std::cout << "\n===== Memory Pool Status ====="
        << "\nTotal Pool Size:    " << m_memorySize << " bytes"
        << "\nCurrent Allocated:  " << m_currentMemorySize << " bytes"
        << "\nDefault Block Size: " << m_blockSize << " bytes"
        << "\nBlock List:\n";

    int blockCount = 0;
    KMemoryBlock* currentBlock = m_blockStart;

    while (currentBlock) {
        std::cout << "\n[Block #" << ++blockCount << "]\n"
                << "Block Size: " << currentBlock->getBlockSize() << " bytes\n"
                << "Memory Range: [" << currentBlock->getPotStart() << " - "
                << currentBlock->getPotEnd() << "]\n"
                << "Is Empty: " << (currentBlock->isEmpty() ? "Yes" : "No") 
                << "\nNode Details:\n";

        currentBlock->showBlockDetails(std::cout);
        currentBlock = currentBlock->getNextBlock();
    }

    std::cout << "\nTotal Blocks: " << blockCount
        << "\n=============================\n";
}