#pragma once

#include "CNode.h"

class CLinkedList {
public:
    CLinkedList();
    ~CLinkedList();

    void Add(int _Value);
    void InsertBeforeEverySecond(int _Value);
    void Print() const;
    CNode* GetLastNode() const;
    void ClearList();

private:
    CNode* Head;
};
