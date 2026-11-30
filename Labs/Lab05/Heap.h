// Tariq Shallow
// November 30, 2026

#ifndef HEAP_H
#define HEAP_H

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Object.h"

using namespace std;

namespace aal
{

template <class T>
class Heap : public Object
{
private:

    vector<T> data;
    bool mode;

    bool compare(const T& lhs, const T& rhs)
    {
        if (mode)
        {
            return lhs > rhs;
        }
        else
        {
            return lhs < rhs;
        }
    }

    size_t parent(size_t idx)
    {
        if (idx > 0)
        {
            return (idx - 1) / 2;
        }

        return 0;
    }

    size_t left(size_t idx)
    {
        return 2 * idx + 1;
    }

    size_t right(size_t idx)
    {
        return 2 * idx + 2;
    }

    void heapify(size_t idx)
    {
        size_t best = idx;
        size_t l = left(idx);
        size_t r = right(idx);

        if (l < data.size() && compare(data[l], data[best]))
        {
            best = l;
        }

        if (r < data.size() && compare(data[r], data[best]))
        {
            best = r;
        }

        if (best != idx)
        {
            T temp = data[idx];
            data[idx] = data[best];
            data[best] = temp;

            heapify(best);
        }
    }

public:

    Heap()
    {
        mode = true;
    }

    Heap(bool m)
    {
        mode = m;
    }

    Heap(const Heap<T>& other)
    {
        data = other.data;
        mode = other.mode;
    }

    Heap<T>& operator=(const Heap<T>& other)
    {
        if (this != &other)
        {
            data = other.data;
            mode = other.mode;
        }

        return *this;
    }

    virtual ~Heap()
    {
    }

    void insert(const T& obj)
    {
        data.push_back(obj);

        size_t idx = data.size() - 1;

        while (idx > 0 && compare(data[idx], data[parent(idx)]))
        {
            size_t p = parent(idx);

            T temp = data[idx];
            data[idx] = data[p];
            data[p] = temp;

            idx = p;
        }
    }

    void remove(size_t idx)
    {
        if (idx >= data.size())
        {
            throw out_of_range("Invalid heap index");
        }

        data[idx] = data[data.size() - 1];
        data.pop_back();

        if (idx < data.size())
        {
            heapify(idx);
        }
    }

    size_t size() const
    {
        return data.size();
    }

    const T& get(size_t idx) const
    {
        if (idx >= data.size())
        {
            throw out_of_range("Invalid heap index");
        }

        return data[idx];
    }

    string toString() const
    {
        stringstream ss;

        ss << "[";

        for (size_t i = 0; i < data.size(); i++)
        {
            ss << data[i];

            if (i < data.size() - 1)
            {
                ss << ", ";
            }
        }

        ss << "]";

        return ss.str();
    }
};


template <typename T>
bool isMaxHeap(const Heap<T>& obj)
{
    for (size_t i = 0; i < obj.size(); i++)
    {
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;

        if (left < obj.size() && obj.get(i) < obj.get(left))
        {
            return false;
        }

        if (right < obj.size() && obj.get(i) < obj.get(right))
        {
            return false;
        }
    }

    return true;
}


template <typename T>
bool isMinHeap(const Heap<T>& obj)
{
    for (size_t i = 0; i < obj.size(); i++)
    {
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;

        if (left < obj.size() && obj.get(i) > obj.get(left))
        {
            return false;
        }

        if (right < obj.size() && obj.get(i) > obj.get(right))
        {
            return false;
        }
    }

    return true;
}

}

#endif