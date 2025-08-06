#include "Heap.h"
#include <iostream>
#include <stdexcept>
using namespace std;
Heap::Heap(size_t capacity)
{
    mData = new Entry[capacity];
    mCapacity = capacity;
    mCount = 0;
}
Heap::Heap(const Heap &other)
{
    this->mCapacity = other.mCapacity;
    this->mCount = other.mCount;
    this->mData = new Entry[mCapacity];
    for (size_t i = 0; i < mCount; i++)
    {
        this->mData[i] = other.mData[i];
    }
}

Heap::Heap(Heap &&other)
{
    this->mCapacity = other.mCapacity;
    this->mCount = other.mCount;
    this->mData = other.mData;
    other.mData = nullptr;
    other.mCount = 0;
    other.mCapacity = 0;
}
Heap::~Heap()
{
    delete[] mData;
    mData = nullptr;
    mCount = 0;
    mCapacity = 0;
}

size_t Heap::capacity() const
{
    return mCapacity;
}
size_t Heap::count() const
{
    return mCount;
}
const Heap::Entry &Heap::lookup(size_t index) const
{
    if (index < mCount)
    {
        return mData[index];
    }
    else
    {
        throw std::out_of_range("Index out of range.");
    }
}
Heap::Entry Heap::pop()
{
    if (mCount == 0)
    {
        throw underflow_error("No elements to pop.");
    }
    Entry result = mData[0];
    mData[0] = mData[mCount - 1];
    mCount--;
    size_t index = 0;
    while (index * 2 + 1 < mCount)
    {
        if (index * 2 + 2 >= mCount)
        {
            if (mData[index * 2 + 1].score < mData[index].score)
            {
                Entry temp = mData[index];
                mData[index] = mData[index * 2 + 1];
                mData[index * 2 + 1] = temp;
            }
            index = index * 2 + 1;
        }
        else
        {
            if (mData[index * 2 + 2].score < mData[index * 2 + 1].score)
            {
                if (mData[index * 2 + 2].score < mData[index].score)
                {
                    Entry temp = mData[index];
                    mData[index] = mData[index * 2 + 2];
                    mData[index * 2 + 2] = temp;
                    index = index * 2 + 2;
                }
                else
                {
                    break;
                }
            }
            else
            {
                if (mData[index * 2 + 1].score < mData[index].score)
                {
                    Entry temp = mData[index];
                    mData[index] = mData[index * 2 + 1];
                    mData[index * 2 + 1] = temp;
                    index = index * 2 + 1;
                }
                else
                {
                    break;
                }
            }
        }
    }
    return result;
}
Heap::Entry Heap::pushpop(const std::string &value, float score)
{
    cout << "PUSHPOP" << endl;
    if (mCount == 0)
    {
        throw underflow_error("No items in heap.");
    }
    Entry result = mData[0];
    Entry pushed;
    pushed.score = score;
    pushed.value = value;
    mData[0] = pushed;
    size_t index = 0;
    while (index * 2 + 1 < mCount)
    {
        if (index * 2 + 2 >= mCount)
        {
            if (mData[index * 2 + 1].score < mData[index].score)
            {
                Entry temp = mData[index];
                mData[index] = mData[index * 2 + 1];
                mData[index * 2 + 1] = temp;
            }
            index = index * 2 + 1;
        }
        else
        {
            if (mData[index * 2 + 2].score < mData[index * 2 + 1].score)
            {
                if (mData[index * 2 + 2].score < mData[index].score)
                {
                    Entry temp = mData[index];
                    mData[index] = mData[index * 2 + 2];
                    mData[index * 2 + 2] = temp;
                    index = index * 2 + 2;
                }
                else
                {
                    break;
                }
            }
            else
            {
                if (mData[index * 2 + 1].score < mData[index].score)
                {
                    Entry temp = mData[index];
                    mData[index] = mData[index * 2 + 1];
                    mData[index * 2 + 1] = temp;
                    index = index * 2 + 1;
                }
                else
                {
                    break;
                }
            }
        }
    }
    return result;
}
void Heap::push(const std::string &value, float score)
{
    if (mCapacity == mCount)
    {
        throw overflow_error("No space.");
    }
    Entry pushed;
    pushed.score = score;
    pushed.value = value;
    mData[mCount] = pushed;
    int index = mCount;
    mCount++;
    while (true)
    {
        int parent = (index - 1) / 2;
        if (parent < 0)
        {
            break;
        }
        else
        {
            if (mData[parent].score > mData[index].score)
            {
                Entry temp = mData[index];
                mData[index] = mData[parent];
                mData[parent] = temp;
                index = parent;
            }
            else
            {
                break;
            }
        }
    }
}
const Heap::Entry &Heap::top() const
{

    if (mCount == 0)
    {
        throw underflow_error("(top()) No items in heap.");
    }
    return mData[0];
}

