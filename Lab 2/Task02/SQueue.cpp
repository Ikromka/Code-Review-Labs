#include <iostream>
#include <stdexcept>

#include "SQueue.h"

using namespace std;

SQueue::SQueue() : Head(nullptr), Tail(nullptr) {
}

bool IsEmpty(const SQueue& _Queue) {
    return _Queue.Head == nullptr;
}

void Enqueue(SQueue& _Queue, int _Value) {
    SNode* NewNode = new SNode{_Value, nullptr};
    if (_Queue.Tail == nullptr) {
        _Queue.Head = NewNode;
    } else {
        _Queue.Tail->Next = NewNode;
    }
    _Queue.Tail = NewNode;
}

int Dequeue(SQueue& _Queue) {
    if (IsEmpty(_Queue)) {
        throw underflow_error("Очередь пуста.");
    }
    SNode* RemovedNode = _Queue.Head;
    const int Value = RemovedNode->Data;
    _Queue.Head = _Queue.Head->Next;
    if (_Queue.Head == nullptr) {
        _Queue.Tail = nullptr;
    }
    delete RemovedNode;
    return Value;
}

void Print(const SQueue& _Queue) {
    SNode* CurrentNode = _Queue.Head;
    while (CurrentNode != nullptr) {
        cout << CurrentNode->Data << ' ';
        CurrentNode = CurrentNode->Next;
    }
    cout << '\n';
}

void Clear(SQueue& _Queue) {
    while (!IsEmpty(_Queue)) {
        Dequeue(_Queue);
    }
}
