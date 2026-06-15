#include <iostream>

#include "CLinkedList.h"

using namespace std;

CLinkedList::CLinkedList() : Head(nullptr) {
}

CLinkedList::~CLinkedList() {
    ClearList();
}

void CLinkedList::Add(int _Value) {
    CNode* NewNode = new CNode(_Value);
    if (Head == nullptr) {
        Head = NewNode;
        return;
    }
    CNode* CurrentNode = Head;
    while (CurrentNode->Next != nullptr) {
        CurrentNode = CurrentNode->Next;
    }
    CurrentNode->Next = NewNode;
}

void CLinkedList::InsertBeforeEverySecond(int _Value) {
    CNode* CurrentNode = Head;
    while (CurrentNode != nullptr && CurrentNode->Next != nullptr) {
        CNode* SecondNode = CurrentNode->Next;
        CNode* NewNode = new CNode(_Value);
        NewNode->Next = SecondNode;
        CurrentNode->Next = NewNode;
        CurrentNode = SecondNode->Next;
    }
}

void CLinkedList::Print() const {
    CNode* CurrentNode = Head;
    while (CurrentNode != nullptr) {
        cout << CurrentNode->Data << ' ';
        CurrentNode = CurrentNode->Next;
    }
    cout << '\n';
}

CNode* CLinkedList::GetLastNode() const {
    CNode* CurrentNode = Head;
    while (CurrentNode != nullptr && CurrentNode->Next != nullptr) {
        CurrentNode = CurrentNode->Next;
    }
    return CurrentNode;
}

void CLinkedList::ClearList() {
    while (Head != nullptr) {
        CNode* RemovedNode = Head;
        Head = Head->Next;
        delete RemovedNode;
    }
}
