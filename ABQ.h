#ifndef ABQ_H
#define ABQ_H
#include <stdexcept>
#include <iostream>
#include <cmath>
// from "public: class ABQ" to the "ABQ& operator" the logic is virtually the same from part 1 so i reused the logic from ABS.h
template<typename T>
class ABQ {
private:
    T * array;
    unsigned int capacity;
    unsigned int CurrSize;
    float ScaleFactor;
//note that since ABS and ABQ are both arrays i used to same resize from ABS.h
    void resize(unsigned int newCapacity) {
        if (newCapacity < 1) {
            newCapacity = 1;
        }
        T *newArray = new T[newCapacity];
        for (unsigned int i = 0; i < CurrSize; ++i) {
            newArray[i] = array[i];
        }
        delete[] array;
        array = newArray;
        capacity = newCapacity;
    }
public:
    // constrcutor for ABQ
    ABQ(unsigned int iCapcity = 1, float ScaleFactor = 2.0f) {
        capacity = iCapcity;
        CurrSize = 0;
        this->ScaleFactor = ScaleFactor;
        array = new T[capacity];
    }
    // the destructor
    ~ABQ(){
        delete[] array;
    }
    ABQ(const ABQ &other) {
        capacity = other.capacity;
        CurrSize = other.CurrSize;
        ScaleFactor = other.ScaleFactor;
        array = new T[capacity];
        for (unsigned int i = 0; i < CurrSize; ++i) {
            array [i] = other.array[i];
        }

    }
    ABQ& operator=(const ABQ &other) {
        if (this != &other) {
            delete[] array; // FIX: was delete[array];
            capacity = other.capacity;
            CurrSize = other.CurrSize;
            ScaleFactor = other.ScaleFactor;
            array = new T[capacity];
            for (unsigned int i = 0; i < CurrSize; ++i) {
                array[i] = other.array[i];
            }
        }
        return *this;
    }
    // adds a new item at the end of the queue
    void enqueue(T item) {
        if (CurrSize == capacity) {
            resize(static_cast<unsigned int>(capacity * ScaleFactor));
        }
        array[CurrSize++] = item; //increments by current size
    }
    //dequeue does the opposite of enqueue and removes an item at the fromt.
    T dequeue() {
        if (CurrSize == 0) {
            throw std::runtime_error("Dequeue operation failed: Queue is empty.");
        }
        T item = array[0];
        for (unsigned int i = 1; i < CurrSize; ++i) {
            array[i - 1] = array[i];
        }
        --CurrSize;
        if (CurrSize > 0 && CurrSize < capacity / ScaleFactor) {
            resize(static_cast<unsigned int>(std::ceil(capacity / ScaleFactor)));
        }
        else if (CurrSize == 0) {
            resize(1);
        }
        return item;
    }
// below the logic is identical to part 1 so i just reused the logic again.
    T peek() const {
        if (CurrSize == 0) {
            throw std::runtime_error("Peek operation failed: Queue is empty.");
        }
        return array[0];
    }
    //below operations are pretty self explanatory from last part.
    unsigned int getSize() const{
        return CurrSize;
    }

    unsigned int getMaxCapacity() const {
        return capacity;
    }

    T* getData() const {
        return array;
    }
};
#endif //ABQ_H
