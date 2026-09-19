#ifndef myString_hpp
#define myString_hpp

#include<iostream>
#define MIN_CAPACITY 8

class myString {
private:
    char* chars;
    int charsCapacity;
    int charsCount;
    
protected:
    friend std::ostream& operator<<(std::ostream& os,  myString const& str);
    friend std::istream& operator>>(std::istream& is, myString& str);
    friend bool operator!=(myString const& left,  myString const& right) ;
    friend bool operator==(myString const& left,  myString const& right) ;
 
public:
    explicit myString(int capacity = MIN_CAPACITY);
    myString(char const* str);
    myString(myString&& other);
    myString(myString const& other);
    myString& operator=(myString&& other);
    myString& operator=(myString const& other);
    void pushBack(char znak);
    void pushBack(char const* str);
    static bool String_isSpace(char znak);
    int Getsize() const ;
    void clear() ;
    int toInt () ;
    ~myString();
};

#endif


