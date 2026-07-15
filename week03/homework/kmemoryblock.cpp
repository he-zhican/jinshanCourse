#include "kmemoryblock.h"
#include <stdexcept>

KMemoryBlock::KMemoryBlock(size_t blockSize) : m_blockSize(blockSize), m_realAddres(nullptr), m_posStart(nullptr),
                                               m_posEnd(nullptr), m_startBlockNode(nullptr), m_nextBlock(nullptr) {
    m_realAddres = new char[m_blockSize]; // 申请一块blockSize大小的内存
    m_posStart = m_realAddres;
    m_posEnd = m_realAddres + m_blockSize;
    m_startBlockNode = new KBlockNode(m_realAddres, m_realAddres + m_blockSize);
}

KMemoryBlock::~KMemoryBlock() {
    delete[] m_realAddres; // 释放申请的内存
    KBlockNode* currentNode = m_startBlockNode;
    while (currentNode != nullptr) {
        KBlockNode* nextNode = currentNode->m_next;
        delete currentNode;     // 释放当前节点
        currentNode = nextNode; // 移动到下一个节点
    }
    m_realAddres = nullptr;
    m_posStart = nullptr;
    m_posEnd = nullptr;
    m_startBlockNode = nullptr;
    m_nextBlock = nullptr;
}

void* KMemoryBlock::allocate(size_t size) {
    KBlockNode* currentNode = m_startBlockNode;
    while (currentNode != nullptr) {
        if (!currentNode->m_used && (static_cast<size_t>(currentNode->m_end - currentNode->m_start) >= size)) {
            if (static_cast<size_t>(currentNode->m_end - currentNode->m_start) > size) {
                // 当前节点空间大于size，分割当前节点
                KBlockNode* newNode = new KBlockNode(currentNode->m_start + size, currentNode->m_end, currentNode, currentNode->m_next, false);
                currentNode->m_end = currentNode->m_start + size;
                currentNode->m_next = newNode;
                if (newNode->m_next != nullptr) {
                    newNode->m_next->m_prev = newNode;
                }
            }
            currentNode->m_used = true;
            m_nodeMap.emplace(currentNode->m_start, currentNode);
            return currentNode->m_start;
        }
        currentNode = currentNode->m_next;
    }
    return nullptr; // 没有足够的空间分配
}

void KMemoryBlock::release(void* ptr) {
    auto it = m_nodeMap.find(ptr);
    if (it == m_nodeMap.end()) {
        throw std::invalid_argument("ptr not found in block.");
    }
    KBlockNode* currentNode = it->second;
    if (!currentNode->m_used) {
        throw std::logic_error("Double free detected");
    }
    currentNode->m_used = false;
    // 合并相邻的空闲节点
    if (currentNode->m_prev != nullptr && !currentNode->m_prev->m_used) {
        currentNode->m_prev->m_end = currentNode->m_end;
        currentNode->m_prev->m_next = currentNode->m_next;
        if (currentNode->m_next != nullptr) {
            currentNode->m_next->m_prev = currentNode->m_prev;
        }
        KBlockNode* tempNode = currentNode;
        currentNode = currentNode->m_prev;
        delete tempNode;
    } 
    if (currentNode->m_next != nullptr && !currentNode->m_next->m_used) {
        currentNode->m_end = currentNode->m_next->m_end;
        KBlockNode* temp = currentNode->m_next;
        currentNode->m_next = temp->m_next;
        if (temp->m_next != nullptr) {
            temp->m_next->m_prev = currentNode;
        }
        delete temp;
    }
    m_nodeMap.erase(ptr); // 从映射表中删除节点
}

void KMemoryBlock::showBlockDetails(std::ostream& os) const {
    size_t totalSize = 0;
    size_t usedSize = 0;
    int nodeIndex = 0;
    
    KBlockNode* currentNode = m_startBlockNode;
    while (currentNode) {
        const size_t nodeSize = currentNode->m_end - currentNode->m_start;
        const bool isUsed = currentNode->m_used;
        
        // 统计总量
        totalSize += nodeSize;
        if (isUsed) usedSize += nodeSize;

        // 输出节点详情
        os << "  Node #" << ++nodeIndex << " ["
           << static_cast<void*>(currentNode->m_start) << " - "
           << static_cast<void*>(currentNode->m_end) << "]\n"
           << "    Size: " << nodeSize << " bytes\n"
           << "    Status: " << (isUsed ? "Used" : "Free") << "\n\n";

           currentNode = currentNode->m_next;
    }

    // 输出块汇总信息
    os << "Block Summary:\n"
       << "  Total Size: " << m_blockSize << " bytes\n"
       << "  Used Space: " << usedSize << " bytes (" 
       << (usedSize*100.0/m_blockSize) << "%)\n"
       << "  Free Space: " << (m_blockSize - usedSize) << " bytes\n"
       << "  Fragments: " << nodeIndex << " nodes\n";
}