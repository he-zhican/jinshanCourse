# ifndef _FLEXIBLE_H_
# define _FLEXIBLE_H_

#include <cstdlib>
#include <limits>
#include <memory>
#include <new>
#include <any>

#include "flexibleallocator.h"

// 基类：支持多态的类型擦除
class AnyValue {
public:
    virtual ~AnyValue() = default;

    virtual std::ostream& printToStream(std::ostream& os) const = 0;

    // 重载全局的 << 运算符（调用虚函数）
    friend std::ostream& operator<<(std::ostream& os, const AnyValue& anyVal) {
        return anyVal.printToStream(os);
    }

    virtual AnyValue* clone() const = 0;
};

// 派生类模板：存储任意类型
template <typename T>
class Value : public AnyValue {
public:
    explicit Value(const T& data) : m_data(data) {}

    // 实现虚函数：直接用 << 输出 m_val
    std::ostream& printToStream(std::ostream& os) const override {
        return os << m_data;  // 依赖 T 本身支持 <<
    }

    T get() const { return m_data; }  // 类型安全的取值

    AnyValue* clone() const override {
        return new Value<T>(m_data);
    }
private:
    T m_data;
};


struct Node {
    AnyValue* m_val;
    Node* m_next;
    Node* m_prev;
};

class FlexibleIterator {
public:
    explicit FlexibleIterator(Node* node) : m_current(node) {}

    AnyValue& operator*() const {
        return *(m_current->m_val);
    }

    // ++it
    FlexibleIterator& operator++() {
        m_current = m_current->m_next;
        return *this;
    }

    // it++
    FlexibleIterator operator++(int) {
        FlexibleIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    // --it
    FlexibleIterator& operator--() {
        m_current = m_current->m_prev;
        return *this;
    }

    // it--
    FlexibleIterator operator--(int) {
        FlexibleIterator tmp = *this;
        --(*this);
        return tmp;
    }

    bool operator==(const FlexibleIterator& other) const {
        return m_current == other.m_current;
    }
    bool operator!=(const FlexibleIterator& other) const {
        return !(*this == other);
    }

    Node* node() const {
        return m_current;
    }

    friend class FlexibleList;
private:
    Node* m_current;
};

class FlexibleList {
public:
    FlexibleList() :m_size(0), m_head(nullptr), m_tail(nullptr) {};

    FlexibleList(const FlexibleList& other) : m_size(0), m_head(nullptr), m_tail(nullptr) {
        Node* curr = other.m_head; 
        while (curr != nullptr) {
            AnyValue* clonedValue = curr->m_val->clone();
            Node* newNode = m_allocator.allocate(1);

            newNode->m_val = clonedValue;
            newNode->m_next = nullptr;
            newNode->m_prev = m_tail;

            if (m_tail == nullptr) {
                m_head = newNode;
                m_tail = newNode;
            }
            else {
                m_tail->m_next = newNode;
                m_tail = newNode;
            }
            m_size++;
            curr = curr->m_next;
        }
    }

    template <typename T>
    FlexibleList(T data) {
        m_head = m_allocator.allocate(1);
        m_head->m_val = new Value<T>(data);
        m_head->m_next = nullptr;
        m_head->m_prev = nullptr;
        m_tail = m_head;
        m_size = 1;
    }

    ~FlexibleList() {
        while (m_head != nullptr) {
            Node* temp = m_head;
            m_head = m_head->m_next;
            m_allocator.deallocate(temp, 1);
        }
        m_tail = nullptr;
    }

    FlexibleIterator begin() const noexcept {
        return FlexibleIterator(m_head);
    }

    FlexibleIterator end() const noexcept {
        return FlexibleIterator(nullptr);
    }

    const FlexibleIterator cbegin() const noexcept {
        return FlexibleIterator(m_head);
    }
    
    const FlexibleIterator cend() const noexcept {
        return FlexibleIterator(nullptr);
    }

    template <typename T>
    void push_back(const T& data) {
        Node* temp = m_allocator.allocate(1);
        temp->m_val = new Value<T>(data);
        temp->m_next = nullptr;
        if (m_tail == nullptr) {
            temp->m_prev = nullptr;
            m_head = temp;
            m_tail = m_head;
        }
        else {
            m_tail->m_next = temp;
            temp->m_prev = m_tail;
            m_tail = temp;
        }
        m_size++;
    }

    template <typename T>
    void push_front(const T& data) {
        Node* temp = m_allocator.allocate(1);
        temp->m_val = new Value<T>(data);
        temp->m_prev = nullptr;
        if (m_head == nullptr) {
            temp->m_next = nullptr;
            m_head = temp;
            m_tail = m_head;
        }
        else {
            m_head->m_prev = temp;
            temp->m_next = m_head;
            m_head = temp;
        }
        m_size++;
    }

    // 在指定位置的前方插入元素
    template <typename T>
    FlexibleIterator insert(const FlexibleIterator position, const T& data) {
        if (position == FlexibleIterator(nullptr)) {
            throw std::out_of_range("Invalid position");
        }

        Node*  temp = m_allocator.allocate(1);
        temp->m_val = new Value<T>(data);
        temp->m_next = position.m_current;
        temp->m_prev = position.m_current->m_prev;

        if (position.m_current->m_prev != nullptr) {
            position.m_current->m_prev->m_next = temp;
        }
        else {
            m_head = temp;
        }

        position.m_current->m_prev = temp;
        m_size++;
        return FlexibleIterator(temp);
    }

    void pop_back() {
        if (m_tail == nullptr) {
            throw std::out_of_range("List is empty");
        }
        Node* temp = m_tail;
        m_tail = m_tail->m_prev;
        if (m_tail != nullptr) {
            m_tail->m_next = nullptr;
        }
        else {
            m_tail = nullptr;
            m_head = nullptr;
        }
        m_allocator.deallocate(temp, 1);
        m_size--;
    }

    void pop_front() {
        if (m_head == nullptr) {
            throw std::out_of_range("List is empty");
        }
        Node* temp = m_head;
        m_head = m_head->m_next;
        if (m_head != nullptr) {
            m_head->m_prev = nullptr;
        }
        else {
            m_head = nullptr;
            m_tail = nullptr;
        }
        m_allocator.deallocate(temp, 1);
        m_size--;
    }

    FlexibleIterator erase(const FlexibleIterator position) {
        if (position == FlexibleIterator(nullptr)) {
            throw std::out_of_range("Invalid position");
        }

        if (position.m_current->m_prev != nullptr) {
            position.m_current->m_prev->m_next = position.m_current->m_next;
        }
        else {
            m_head = position.m_current->m_next;
        }

        if (position.m_current->m_next != nullptr) {
            position.m_current->m_next->m_prev = position.m_current->m_prev;
        }
        else {
            m_tail = position.m_current->m_prev;
        }
        // 迭代器指向删除节点的下一个节点
        FlexibleIterator deleteNextNodeIt = FlexibleIterator(position.m_current->m_next);
        m_allocator.deallocate(position.m_current, 1);
        m_size--;
        return deleteNextNodeIt;
    }

    template <typename T>
    T front() const {
        if (m_head == nullptr) {
            throw std::out_of_range("list is empty");
        }
        if (auto derived = dynamic_cast<Value<T>*>(m_head->m_val)) {
            return derived->get();
        }
        throw std::bad_cast();  // 类型不匹配
    }

    template <typename T>
    T back() const {
        if (m_tail == nullptr) {
            throw std::out_of_range("list is empty");
        }
        if (auto derived = dynamic_cast<Value<T>*>(m_tail->m_val)) {
            return derived->get();
        }
        throw std::bad_cast();  // 类型不匹配
    }

    size_t size() const {
        return m_size;
    }

private:
    size_t m_size;  // 列表的长度
    Node* m_head;  // 头节点指针，指向第一个元素
    Node* m_tail;  // 尾节点指针，指向最后一个元素
    FlexibleAllocator<Node> m_allocator;  // 内存分配器
};

# endif