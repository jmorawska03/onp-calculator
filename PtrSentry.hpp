#ifndef PtrSentry_hpp
#define PtrSentry_hpp

#include <stdio.h>
template<typename T>
struct PtrSentry {
    T* ptr;
    
    operator bool() const {
        return ptr != nullptr;
    }
    
    ~PtrSentry() {
        delete ptr;
    }
    
    PtrSentry(T* _ptr = nullptr) : ptr(_ptr){}
    
    PtrSentry(PtrSentry&& other) : ptr(nullptr) {
            ptr = other.ptr;
            other.ptr = nullptr;
    }
    
    PtrSentry& operator=(PtrSentry&& other) {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
            return *this;
    }
    
    T* operator->() {
        return ptr;
    }

};
#endif
