#include <iostream>
#include "flexiblelist.h"
#include<vector>
#include<algorithm>

class Person {
public:
    Person() : m_name(""), m_age(0) {}
    Person(std::string name, int age) : m_name(name), m_age(age) {}

    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        os << "name:" << p.m_name << ", age:" << p.m_age;
        return os;
    }

    int getAge() const {
        return m_age;
    }

private:
    std::string m_name;
    int m_age;
};

// 排序实现（模板函数）
template <typename T, typename Compare>
void sortImpl(std::vector<Node*>& nodes, Compare compare) {
    std::vector<std::pair<Node*, T>> elements;
    for (Node* node : nodes) {
        if (auto* value = dynamic_cast<Value<T>*>(node->m_val)) {
            elements.emplace_back(node, value->get());
        }
    }

    std::vector<T> values;
    values.reserve(elements.size());
    for (auto& pair : elements) {
        values.push_back(pair.second);
    }

    std::sort(values.begin(), values.end(), compare);

    for (size_t i = 0; i < elements.size(); ++i) {
        Node* node = elements[i].first;
        delete node->m_val;
        node->m_val = new Value<T>(values[i]);
    }
}

// 高级排序函数（模板化）
template <typename T, typename Compare = std::less<T>>
void advancedSort(FlexibleIterator begin, FlexibleIterator end, Compare compare = Compare()) {
    std::vector<Node*> nodes;
    for (auto it = begin; it != end; ++it) {
        nodes.push_back(it.node());
    }
    sortImpl<T>(nodes, compare);
}

// 打印指定类型数据
template <typename T>
void print_advancedSort(FlexibleList& list) {
    std::vector<T> elements;
    for (auto it = list.begin(); it != list.end(); ++it) {
        if (auto* value = dynamic_cast<Value<T>*>(it.node()->m_val)) {
            elements.push_back(value->get());
        }
    }

    if (elements.empty()) {
        std::cout << "No elements of type " << typeid(T).name() << " found.\n";
        return;
    }

    std::cout << "Elements of type " << typeid(T).name() << ": [";
    for (size_t i = 0; i < elements.size(); ++i) {
        std::cout << elements[i];
        if (i != elements.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
}

void testSort() {
    Person p1("jack", 20);
    Person p2("rose", 30);
    Person p3("flank", 36);
    FlexibleList dblist;

    dblist.push_back(100);
    dblist.push_back(200);
    dblist.push_back(30);
    dblist.push_back(3.14);
    dblist.push_back(9.87);
    dblist.push_back(27);
    dblist.push_back(39);
    dblist.push_back(15);
    dblist.push_back(std::string("test"));
    dblist.push_back(std::string("hello"));
    dblist.push_back(p1);
    dblist.push_back(p2);
    dblist.push_back(p3);

    advancedSort<int>(dblist.begin(), dblist.end());
    advancedSort<int>(dblist.begin(), dblist.end(), [](int a, int b) { return a > b; });

    print_advancedSort<int>(dblist);
    advancedSort<Person>(dblist.begin(), dblist.end(), [](Person p1, Person p2) {return p1.getAge() > p2.getAge(); });
    print_advancedSort<Person>(dblist);
}


void testList() {
    // 测试默认构造函数
    FlexibleList list1;
    std::cout << "Empty list size: " << list1.size() << std::endl;

    // 测试单元素构造函数
    FlexibleList list2(std::string("string"));
    std::cout << "Single-element list front: " << list2.front<std::string>() << std::endl;

    // 测试push_back和push_front
    list1.push_back(42);              // int
    list1.push_back(3.14);            // double
    list1.push_back(50);              // int
    list1.push_back(std::string("world"));  // std::string

    std::cout << "\nAfter push operations:" << std::endl;
    for (auto it = list1.begin(); it != list1.end(); ++it) {
        std::cout << (*it) << " ";
    }
    std::cout << std::endl;

    // 测试拷贝构造函数
    FlexibleList list3 = list1;
    std::cout << "\nCopied list:" << std::endl;
    for (const auto& item : list3) {
        std::cout << item << " ";
    }
    std::cout << std::endl;

    // 测试insert
    auto it = list1.begin();
    ++it; // 移动到第二个元素
    list1.insert(it, 99);

    std::cout << "\nAfter insert:" << std::endl;
    for (const auto& item : list1) {
        std::cout << item << " ";
    }
    std::cout << std::endl;

    //// 测试pop_front和pop_back
    list1.pop_front();
    list1.pop_back();

    std::cout << "\nAfter pop operations:" << std::endl;
    for (const auto& item : list1) {
        std::cout << item << " ";
    }
    std::cout << std::endl;

    //// 测试erase
    it = list1.begin();
    ++it; // 移动到第二个元素
    it = list1.erase(it);

    std::cout << "\nAfter erase:" << std::endl;
    for (const auto& item : list1) {
        std::cout << item << " ";
    }
    std::cout << std::endl;

    // 测试front和back
    std::cout << "\nFront: " << list1.front<int>() << ", Back: " << list1.back<int>() << std::endl;

    // 测试边界条件
    std::cout << "\nTesting edge cases:" << std::endl;
    FlexibleList emptyList;

    try {
        // 应该输出错误信息
        emptyList.front<int>();
        emptyList.back<int>();
        emptyList.pop_front();
        emptyList.pop_back();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    // 测试析构函数
    {
        FlexibleList tempList;
        tempList.push_back(10);
        tempList.push_back(20);
    } // 这里会调用析构函数

    std::cout << "\nDestructor test passed" << std::endl;

    std::cout << "\nAll tests completed." << std::endl;
}

int main() {

    testList();

    //testSort();

    return 0;
}