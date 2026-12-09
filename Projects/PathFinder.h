
#ifndef PATHFINDER_H
#define PATHFINDER_H

#include <iostream>
#include <string>
#include "Grid.h"
#include "Node.h"

using namespace std;
using namespace aap;

// Stores a position and the path used to reach it.
struct SearchState
{
    Point position;
    string path;
};

// Queue for Breadth-First Search
template <class T>
class Queue
{
    private:
    Node<T>* front;
    Node<T>* rear;

    public:
    Queue()
    {
        front = nullptr;
        rear = nullptr;
    }

    ~Queue()
    {
        destroy(front);
    }

    bool empty() const
    {
        return front == nullptr;
    }

    void push(const T& value)
    {
        Node<T>* temp = new Node<T>(value);

        if(empty())
        {
            front = temp;
            rear = temp;
        }
        else
        {
            rear->next() = temp;
            rear = temp;
        }
    }

    T pop()
    {
        Node<T>* temp = front;
        T value = temp->data();

        front = front->next();
        delete temp;

        if(front == nullptr)
        {
            rear = nullptr;
        }

        return value;
    }
};

// Stack for Depth-First Search
template <class T>
class Stack
{
    private:
    Node<T>* top;

    public:
    Stack()
    {
        top = nullptr;
    }

    ~Stack()
    {
        destroy(top);
    }

    bool empty() const
    {
        return top == nullptr;
    }

    void push(const T& value)
    {
        Node<T>* temp = new Node<T>(value);

        temp->next() = top;
        top = temp;
    }

    T pop()
    {
        Node<T>* temp = top;
        T value = temp->data();

        top = top->next();
        delete temp;

        return value;
    }
};

// Breadth-First Search
inline string PathFinderBreadth(const Grid& g)
{
    Grid board = g;
    board.reset();

    Queue<SearchState> queue;

    Point (*move[4])(const Point&) = {
        &up, &down, &left, &right
    };

    char directions[4] = {'u', 'd', 'l', 'r'};

    SearchState start;
    start.position = board.start();
    start.path = "";

    queue.push(start);
    board.visit(start.position);

    while(!queue.empty())
    {
        SearchState current = queue.pop();

        if(current.position == board.end())
        {
            return current.path;
        }

        for(int i = 0; i < 4; i++)
        {
            Point next = move[i](current.position);

            if(next == current.position)
            {
                continue;
            }

            if(next == board.end())
            {
                return current.path + directions[i];
            }

            if(!board.visited(next))
            {
                SearchState neighbor;

                neighbor.position = next;
                neighbor.path = current.path + directions[i];

                board.visit(next);
                queue.push(neighbor);
            }
        }
    }

    return "";
}

// Depth-First Search
inline string PathFinderDepth(const Grid& g)
{
    Grid board = g;
    board.reset();

    Stack<SearchState> stack;

    Point (*move[4])(const Point&) = {
        &up, &down, &left, &right
    };

    char directions[4] = {'u', 'd', 'l', 'r'};

    SearchState start;
    start.position = board.start();
    start.path = "";

    stack.push(start);

    while(!stack.empty())
    {
        SearchState current = stack.pop();

        if(current.position == board.end())
        {
            return current.path;
        }

        if(current.position != board.start() &&
           board.visited(current.position))
        {
            continue;
        }

        board.visit(current.position);

        // Reverse insertion preserves movement priority.
        for(int i = 3; i >= 0; i--)
        {
            Point next = move[i](current.position);

            if(next == current.position)
            {
                continue;
            }

            if(next == board.end() || !board.visited(next))
            {
                SearchState neighbor;

                neighbor.position = next;
                neighbor.path = current.path + directions[i];

                stack.push(neighbor);
            }
        }
    }

    return "";
}

#endif