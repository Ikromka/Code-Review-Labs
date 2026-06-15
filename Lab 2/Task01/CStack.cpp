#include <iostream>

#include "CStack.h"

using namespace std;

CStack::CStack() : Top(nullptr) {
}

CStack::~CStack() {
    _Clear();
}

void CStack::Push(int _Data) {
    CNode* NewNode = new CNode(_Data);
    NewNode->Next = Top;
    Top = NewNode;
}

bool CStack::Pop(int& _Data) {
    if (IsEmpty()) {
        return false;
    }
    CNode* RemovedNode = Top;
    _Data = RemovedNode->Data;
    Top = Top->Next;
    delete RemovedNode;
    return true;
}

void CStack::Show() const {
    CNode* CurrentNode = Top;
    while (CurrentNode != nullptr) {
        cout << CurrentNode->Data << ' ';
        CurrentNode = CurrentNode->Next;
    }
    cout << '\n';
}

void CStack::ShowAddress() const {
    cout << Top;
}

bool CStack::IsEmpty() const {
    return Top == nullptr;
}

void CStack::_Clear() {
    int RemovedValue;
    while (Pop(RemovedValue)) {
    }
}
