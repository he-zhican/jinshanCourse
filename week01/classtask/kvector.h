#include <iostream>
using namespace std;

template <typename T>
class KVector
{
public:
    KVector(int len = 10) : m_cap(len), m_pos(0) {
        m_data = new T[m_cap];
        m_start = m_data;
    }

    ~KVector() {
        delete[] m_data;
    }

    void emplace_back(const T& val) {
        // 当内存空间不足是时，将内存空间翻倍
        if (m_pos >= m_cap) {
            resize();
        }
        m_data[m_pos++] = val;
    }

    T pop_back() {
        if (m_pos == 0) {
            throw out_of_range("KVector is empty");
        }
        return m_data[--m_pos];
    }

    int size() const {
        return m_pos;
    }

    int getCap() const {
        return m_cap;
    }

    T* cbegin() const {
        return m_start;
    }

    T* cend() const {
        return m_start + m_pos;
    }

    T operator[] (int n) {
        if (n < 0 || n >= m_pos) {
            throw out_of_range("Index out of range");
        }
        return m_data[n];
    }

protected:
    void resize() {
        m_cap *= 2;
        T* new_data = new T[m_cap];
        for (int i = 0; i < m_pos; ++i) {
            new_data[i] = m_data[i];
        }
        delete[] m_data;
        m_data = new_data;
        m_start = m_data;
    }

    T* m_data;   // 申请数组堆区空间的首地址
    T* m_start;  // 保存数组的起始位置
    int m_cap;   // 数组的长度
    int m_pos;   // 下一个数据要插入的位置
};