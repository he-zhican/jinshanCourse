# ifndef _MYSHAREDPTR_H__
# define _MYSHAREDPTR_H__


template <typename T>
class MySharedPtr {
public:
    explicit MySharedPtr(T* ptr = nullptr) : m_ptr(ptr), m_userCount(new size_t(1)) {}

    explicit MySharedPtr(const MySharedPtr<T>& sp) : m_ptr(sp.m_ptr), m_userCount(sp.m_userCount) {
        if (m_userCount != nullptr) {
            (*m_userCount)++;
        }
    }
    
    MySharedPtr& operator=(const MySharedPtr<T>& sp) {
        if (this != &sp) {
            release();
            this->m_ptr = sp.m_ptr;
            this->m_userCount = sp.m_userCount;
            if (m_userCount != nullptr) {
                (*m_userCount)++;
            }
        }

        return *this;
    }

    ~MySharedPtr() {
        release();
    }

    T& operator*() const {
        return *m_ptr;
    }
    T* operator->() const {
        return m_ptr;
    }
    int useCount() const {
        return *m_userCount;
    }
    T* get() const {
        return m_ptr;
    }
    void reset(T* ptr) {
        release();
        m_ptr = ptr;
        m_userCount = ptr ? new size_t(1) : nullptr;
    }

private:
    T* m_ptr;
    size_t* m_userCount;

    void release() {
        if (m_userCount != nullptr) {
            if (--(*m_userCount) == 0) {
                delete m_ptr;
                delete m_userCount;
                m_ptr = nullptr;
                m_userCount = nullptr;
            }
        }
    }
};

# endif
