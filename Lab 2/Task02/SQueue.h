#pragma once

struct SNode {
    int Data;
    SNode* Next;
};

struct SQueue {
    SNode* Head;
    SNode* Tail;

    SQueue();
};

bool IsEmpty(const SQueue& _Queue);
void Enqueue(SQueue& _Queue, int _Value);
int Dequeue(SQueue& _Queue);
void Print(const SQueue& _Queue);
void Clear(SQueue& _Queue);
