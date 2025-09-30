#ifndef ABS_H
#define ABS_H
#include <stdexcept>
#include <iostream>
#include <cmath>
//template is required so any var type can be passed
template<typename T>
class ABS {
//Below dynamically allocates array and intializes the max capacity, current number of elements, and whetehr to increase or decrese the array.
private:
    T * array;
    unsigned int capacity;
    unsigned int CurrSize;
    float ScaleFactor;

    void resize(unsigned int newCapacity) {
    if (newCapacity < 1) {
        newCapacity = 1;
    }
        T * NewArray = new T[newCapacity];
        for (unsigned int i = 0; i < CurrSize; ++i) {
            NewArray[i] = array[i];
        }
        delete[] array; //deletes the old array from the program
        array = NewArray; //updates the array pointer to point at the Newarray
        capacity = newCapacity; // updates capacity accordingly.
    }
public: //this is the constructor for the class

    ABS(int iCapacity = 1, float ScaleFactor = 2.0f) {
        capacity = iCapacity;
        CurrSize = 0;
        this -> ScaleFactor = ScaleFactor;
        array = new T[capacity];
    }
    //this is the destructor for ABS().
    ~ABS() {
        delete[] array;
    }
    //below is the copy constructor for this ABS.
    ABS(const ABS& other) {
        capacity = other.capacity;
        CurrSize = other.CurrSize;
        ScaleFactor = other.ScaleFactor;
        array = new T[capacity];
        for (unsigned int i = 0; i < CurrSize; ++i) {
            array[i] = other.array[i]; //copy elements
        }
    }
    //copy assignment operator below: this ensures a deep copy of the array.
    ABS& operator=(const ABS& other) {
        if (this != &other) {
            delete[] array;
            capacity = other.capacity;
            CurrSize = other.CurrSize;
            ScaleFactor = other.ScaleFactor;
            array = new T[capacity];
            for (unsigned int i = 0; i < CurrSize; ++i) {
                array[i] = other.array[i];
            }
        }
        return * this;
    }
    //void push adds a new item to the stack. IF the capacity happens to be full it will resize it with the resize func below.
    void push(T item) {
        if (CurrSize == capacity) {
            resize(static_cast<unsigned int>(capacity * ScaleFactor));
        }
        array[CurrSize++] = item; //adds an item and increment size
    }
    //this func pop will return the first item in stack and remove it from the total stack. it will resize the array down. unless its empty than an error will arise. notice for resize its the inverse of push
    T pop() {
        if (CurrSize == 0) {
            throw std::runtime_error("Pop operation failed: Stack is empty.");
        }
        T item = array[--CurrSize];
        if (CurrSize > 0 && CurrSize < capacity / ScaleFactor) {
            resize(static_cast<unsigned int>(std::ceil(capacity / ScaleFactor))); //using cmath i rounded it up.
        }
        else if (CurrSize == 0) {
            resize(1);
        }
        return item;
    }
    // T peek is very similar to pop except it only returns the top item without removing it from the stack.
    T peek() const {
        if (CurrSize == 0) {
            throw std::runtime_error("Peek operation failed: Stack is empty.");
        }
        return array[CurrSize - 1];
    }
    //this returns teh size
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


#endif

