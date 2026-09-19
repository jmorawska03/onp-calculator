
#include "myString.hpp"
#include<iostream>
#define RESIZING 2
#define MIN_ALOCATION 1

std::ostream& operator<<(std::ostream& os,  myString const& str) {
    for (int i=0; i<str.charsCount; ++i)
        os << str.chars[i];
    return os;
}

std::istream& operator>>(std::istream& is, myString& str) {
    str.clear();
    char znak;

     do {
         znak = getchar();
     } while (myString::String_isSpace(znak));

     while (znak != EOF && !myString::String_isSpace(znak)) {
         str.pushBack(znak);
         znak = getchar();
     }
     return is;
}
 

bool operator!=(myString const& left,  myString const& right) {
    if (left.Getsize() != right.Getsize())
        return true;

    for (int i=0; i<left.Getsize(); i++)
        if (left.chars[i] != right.chars[i])
            return true;
    
    return false;
}

bool operator==(myString const& left,  myString const& right) {
    return !(left != right);
}

myString::myString(int capacity) : chars{new char[capacity]}, charsCapacity{capacity}, charsCount{0}{}

myString::myString(char const* str) : chars{nullptr}, charsCapacity{0}, charsCount{0}{
    pushBack(str);
}

myString::myString(myString&& other) : chars{other.chars}, charsCapacity{other.charsCapacity}, charsCount{other.charsCount}{
    other.chars = nullptr;
    other.charsCapacity = 0;
    other.charsCount = 0;
}

myString::myString(myString const& other) : chars{new char[other.charsCapacity]}, charsCapacity{other.charsCapacity}, charsCount{other.charsCount}{
    for (int i=0; i<other.charsCount; ++i)
        chars[i] = other.chars[i];
}

myString& myString::operator=(myString&& other) {
    delete[] chars;
    chars = other.chars;
    charsCapacity = other.charsCapacity;
    charsCount = other.charsCount;

    other.chars = nullptr;
    other.charsCapacity = 0;
    other.charsCount = 0;
    return *this;
}

myString& myString::operator=(myString const& other) {
    char* newChars = new char[other.charsCapacity];
    for (int i=0; i<other.charsCount; ++i)
        newChars[i] = other.chars[i];

    delete[] chars;
    chars = newChars;
    charsCapacity = other.charsCapacity;
    charsCount = other.charsCount;
    return *this;
}

void myString::pushBack(char znak) {
    if (charsCapacity <= charsCount) {
        char* newChars = new char[RESIZING * (MIN_ALOCATION + charsCapacity)];
        for (int i=0; i<charsCount; i++)
            newChars[i] = chars[i];
        delete[] chars;
        chars = newChars;
        charsCapacity = RESIZING * (MIN_ALOCATION + charsCapacity);
    }
    chars[charsCount++] = znak;
}

void myString::pushBack(char const* str) {
    for (int i=0; str[i]; i++)
        pushBack(str[i]);
}

bool myString::String_isSpace(char znak) {
        return (znak == ' ' || znak == '\t' || znak == '\n');
}


int myString::Getsize() const {
    return charsCount;
}


void myString::clear() {
    charsCount = 0;
}


int myString::toInt() {
    int pow10 = 1;
    int result = 0;

    for (int i=Getsize()-1; i>=0; --i) {
        result += (chars[i]-'0') * pow10;
        pow10 *= 10;
    }
    return result;
}


myString::~myString() {
    delete[] chars;
 
}
