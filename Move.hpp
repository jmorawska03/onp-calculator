
#ifndef Move_hpp
#define Move_hpp


template<typename T>

constexpr T&& move(T& arg) {
    return static_cast<T&&>(arg);
}

#endif
