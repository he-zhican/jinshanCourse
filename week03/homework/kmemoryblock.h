#ifndef _KMEMORYBLOCK_H_
#define _KMEMORYBLOCK_H_

// #include "kblocknode.h"
#include <unordered_map>
#include <iostream>

class KMemoryBlock {
public:
    explicit KMemoryBlock(size_t blockSize);
    ~KMemoryBlock();
    void* allocate(size_t size); // 当前块分配内存
    void release(void* ptr);     // 当前块释放内存
    void showBlockDetails(std::ostream& os) const;
    KMemoryBlock* getNextBlock() const { return m_nextBlock; };
    void setNextBlock(KMemoryBlock* nextBlock) { m_nextBlock = nextBlock; };
    size_t getBlockSize() const { return m_blockSize; };
    void* getPotStart() const {return m_posStart;};
    void* getPotEnd() const {return m_posEnd;};
    bool isInBlock(void* ptr) const { return ptr && (ptr >= m_posStart) && (ptr < m_posEnd); }; // 判断address是否在当前块中
    bool isEmpty() const {  // 判断当前块是否为空
        return m_startBlockNode ? (!m_startBlockNode->m_used && !m_startBlockNode->m_next) : true;
    };

private:
    class KBlockNode {
    public:
        KBlockNode(char* start, char* end, KBlockNode* prev = nullptr,
                   KBlockNode* next = nullptr, bool used = false)
            : m_start(start), m_end(end), m_prev(prev), m_next(next), m_used(used) {
        }
        char* m_start;
        char* m_end;
        KBlockNode* m_prev;
        KBlockNode* m_next;
        bool m_used; // 表示当前node是否被使用
    };
    size_t m_blockSize;
    char* m_realAddres;
    void* m_posStart;
    void* m_posEnd;
    KBlockNode* m_startBlockNode;
    KMemoryBlock* m_nextBlock;
    std::unordered_map<void*, KBlockNode*> m_nodeMap; // 节点映射表，用于跟踪已分配的节点
};

#endif // _KMEMORYBLOCK_H_