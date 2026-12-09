
#ifndef NODE_H
#define NODE_H

#include <iostream>
#include <string>

namespace aap
{
    template <class T>
    class Node
    {
        private:
        T value;
        Node<T>* links[2];

        public:
        Node()
        {
            value = T();
            links[0] = nullptr;
            links[1] = nullptr;
        }

        Node(const T& obj)
        {
            value = obj;
            links[0] = nullptr;
            links[1] = nullptr;
        }

        Node(const Node<T>& obj)
        {
            value = obj.value;
            links[0] = nullptr;
            links[1] = nullptr;
        }

        Node<T>& operator=(const Node<T>& rhs)
        {
            if(this != &rhs)
            {
                value = rhs.value;
            }
            return *this;
        }

        ~Node() {}

        const T& data() const {return value;}

        T& data() {return value;}

        const Node<T>* prev() const {return links[0];}

        Node<T>*& prev() {return links[0];}

        const Node<T>* next() const {return links[1];}

        Node<T>*& next() {return links[1];}
    };

    template <typename T>
    Node<T>* clone(Node<T>* rt)
    {
        if(rt == nullptr) {return nullptr;}

        Node<T>* cp = new Node<T>(rt->data());
        Node<T>* c = cp;
        Node<T>* r = rt;

        while(r->next() != nullptr)
        {
            c->next() = new Node<T>(r->next()->data());
            c->next()->prev() = c;
            c = c->next();
            r = r->next();
        }
        return cp;
    }

    template <typename T>
    void destroy(Node<T>*& rt)
    {
        while(rt != nullptr)
        {
            Node<T>* t = rt;
            rt = rt->next();
            delete t;
        }
    }
}

#endif