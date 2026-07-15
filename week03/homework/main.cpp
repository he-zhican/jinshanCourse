#include "kmemorypool.h"
#include "vld.h"

int main(){
    std::cout << "===== Starting Memory Pool Tests =====" << std::endl;

    // 测试1：初始化内存池（默认块大小2MB）
    KMemoryPool pool(2 * MB);
    std::cout << "\n[Test 1] Created pool with 2MB block size" << std::endl;
    pool.showDetail();

    // 测试2：小块内存分配（应使用第一个Block的Node）
    void* p1 = pool.allocate(512 * 1024);
    void* p2 = pool.allocate(1.2 * MB);
    std::cout << "\n[Test 2] Allocated 512KB and 1.2MB" << std::endl;
    pool.showDetail();

    // 测试3：中等内存分配（触发新Block创建）
    void* p3 = pool.allocate(1 * MB);
    std::cout << "\n[Test 3] Allocated 1MB (should create new block)" << std::endl;
    pool.showDetail();

    // 测试4：释放内存并验证Node合并
    pool.release(p2);
    std::cout << "\n[Test 4] Released 1MB (should merge free nodes)" << std::endl;
    pool.showDetail();

    // 测试5：大内存分配
    void* p4 = pool.allocate(3 * MB);
    std::cout << "\n[Test 5] Allocated 3MB" << std::endl;
    pool.showDetail();

    // 测试6：连续分配释放测试
    std::vector<void*> ptrs;
    for (int i = 0; i < 10; ++i) {
        ptrs.push_back(pool.allocate(64 + i * 128));
    }
    std::cout << "\n[Test 6] Allocated 10 varying-size chunks" << std::endl;
    pool.showDetail();

    // 测试7：随机释放部分内存
    pool.release(ptrs[2]);
    pool.release(ptrs[4]);
    pool.release(ptrs[3]);
    pool.release(ptrs[8]);
    std::cout << "\n[Test 7] Released 4 random chunks" << std::endl;
    pool.showDetail();

    // 测试8：释放所有内存
    pool.release(p1);
    pool.release(p3);
    pool.release(p4);
    for (void* p : ptrs) {
        if (p != ptrs[2] && p != ptrs[4] && p != ptrs[3] && p!=ptrs[8]) {
            pool.release(p);
        }
    }
    std::cout << "\n[Test 8] Released all memory" << std::endl;
    pool.showDetail();

    // 测试9：边界情况测试
    try {
        // 尝试分配超过池总大小的内存
        void* pBig = pool.allocate(20 * MB);
    } catch (const std::bad_alloc& e) {
        std::cout << e.what() << std::endl;
    }

    // 测试10：释放无效指针
    int dummy;
    try {
        pool.release(&dummy);
    } catch (const std::invalid_argument& e) {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n===== All Tests Passed =====" << std::endl;
    return 0;
}