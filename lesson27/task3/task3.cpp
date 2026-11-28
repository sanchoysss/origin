#include <iostream>


template<typename T>
class UniquePtr {
public:
    explicit UniquePtr(T* ptr = nullptr) : stored_ptr{ ptr } {}

    UniquePtr(const UniquePtr& other) = delete;
    UniquePtr& operator=(const UniquePtr& other) = delete;

    T& operator*() const {
        return *stored_ptr;
    }

    T* release() {
        T* saved_ptr = stored_ptr;
        stored_ptr = nullptr;
        return saved_ptr;
    }

    ~UniquePtr() {
        if (stored_ptr != nullptr) {
            std::cout << "Memory deleted\n";
            delete stored_ptr;
        }
    }

    void reset(T* new_ptr = nullptr) {
        if (stored_ptr == new_ptr) {
            return;
        }
        if (stored_ptr != nullptr) {
            delete stored_ptr;
        }

        stored_ptr = new_ptr;
    }

    T* get() const {
        return stored_ptr;
    }

private:
    T* stored_ptr{ nullptr };

};

int main()
{
    UniquePtr<int> p(new int(10));
    std::cout << *p << std::endl;

    *p = 20;
    std::cout << *p << std::endl;

    int* raw = p.release();  
    std::cout << *raw << std::endl; 
    delete raw;   


    UniquePtr<int> n(new int(4));
    std::cout << *n << std::endl;
    return 0;

}
