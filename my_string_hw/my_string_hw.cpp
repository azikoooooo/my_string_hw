#include <iostream>
#pragma once
#include <iostream>
#include <cassert>
#include <cstring>
using namespace std;

class myString {
private:
    size_t _length = 0;
    size_t _capacity = 16;
    char* _text = nullptr;
    void setText(const char* text);


public:

    size_t size() const;
    size_t capacity() const;
    const char* print() const;
    myString();


    myString(const char* text);
    myString(const myString& other);
    ~myString();
    myString& operator=(const myString& other);


    char& at(size_t index);
    void clear();
    void reserve(size_t newCapacity);
    myString& append(const char* text);
};



void myString::setText(const char* text) {
    if (text == nullptr) return;

    this->_length = strlen(text);
    if (this->_length >= this->_capacity) {
        this->_capacity = this->_length + 1;
    }

    delete[] this->_text;
    this->_text = new char[this->_capacity];
    strcpy_s(this->_text, this->_capacity, text);
}

size_t myString::size() const { return this->_length; }

size_t myString::capacity() const { return this->_capacity; }

const char* myString::print() const { return this->_text; }

myString::myString() {

    this->_text = new char[this->_capacity];
    this->_text[0] = '\0';
    this->_length = 0;
}

myString::myString(const char* text) {
    this->setText(text);
}

myString::myString(const myString& other) {
    this->_capacity = other._capacity;
    this->setText(other._text);
}

myString::~myString() {
    delete[] this->_text;
}

myString& myString::operator=(const myString& other) {
    if (this != &other) {
        this->_capacity = other._capacity;
        this->setText(other._text);
    }
    return *this;
}
char& myString::at(size_t index) {
    assert(index < this->_length && "ERR");
    return this->_text[index];
}

void myString::clear() {
    this->_length = 0;
    if (this->_text) this->_text[0] = '\0';
}

void myString::reserve(size_t newCapacity) {
    if (newCapacity <= this->_capacity) return;

    char* temp = new char[newCapacity];
    if (this->_text) {
        strcpy_s(temp, newCapacity, this->_text);
        delete[] this->_text;
    }
    this->_text = temp;
    this->_capacity = newCapacity;
}

myString& myString::append(const char* text) {
    if (text == nullptr) return *this;


    size_t addLen = strlen(text);
    size_t newTotalLen = this->_length + addLen;


    if (newTotalLen >= this->_capacity) {
        this->reserve(newTotalLen + 1);
    }

    for (size_t i = 0; i < addLen; i++) {
        this->_text[this->_length + i] = text[i];
    }


    this->_length = newTotalLen;
    this->_text[this->_length] = '\0';


    return *this;
}
int main() {
    myString s("Salam ");
    s.append("World )");


    cout << "Metn:" << s.print() << endl;
    cout << "Uzunluq:" << s.size() << "  Storage: " << s.capacity() << endl;

    s.at(0) = 'C';
    cout << "Deyishildi.: " << s.print() << endl;

    return 0;
}