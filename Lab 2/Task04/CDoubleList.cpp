#include <iostream>

#include "CDoubleList.h"

using namespace std;

CDoubleList::CDoubleList() : Head(nullptr) {
}

CDoubleList::~CDoubleList() {
    _Clear();
}

void CDoubleList::Add(int _Value) {
    SNode* NewNode = new SNode{_Value, nullptr, nullptr, false};
    if (Head == nullptr) {
        NewNode->Next = NewNode;
        NewNode->Previous = NewNode;
        Head = NewNode;
        return;
    }
    SNode* Tail = Head->Previous;
    NewNode->Previous = Tail;
    NewNode->Next = Head;
    Tail->Next = NewNode;
    Head->Previous = NewNode;
}

bool CDoubleList::Remove(SNode* _Node) {
    if (_Node == nullptr || Head == nullptr) {
        return false;
    }
    if (_Node->Next == _Node) {
        delete _Node;
        Head = nullptr;
        return true;
    }
    _Node->Previous->Next = _Node->Next;
    _Node->Next->Previous = _Node->Previous;
    if (Head == _Node) {
        Head = _Node->Next;
    }
    delete _Node;
    return true;
}

void CDoubleList::RemoveMatchingNeighbors() {
    _MarkNodesForRemoval();
    _RemoveMarkedNodes();
}

void CDoubleList::Print() const {
    if (Head == nullptr) {
        cout << "Список пуст.\n";
        return;
    }
    const SNode* CurrentNode = Head;
    do {
        cout << CurrentNode->Data << ' ';
        CurrentNode = CurrentNode->Next;
    } while (CurrentNode != Head);
    cout << '\n';
}

const CDoubleList::SNode* CDoubleList::GetLastNode() const {
    return Head == nullptr ? nullptr : Head->Previous;
}

void CDoubleList::_MarkNodesForRemoval() {
    if (Head == nullptr) {
        return;
    }
    SNode* CurrentNode = Head;
    do {
        CurrentNode->bShouldRemove =
            CurrentNode->Previous->Data == CurrentNode->Next->Data;
        CurrentNode = CurrentNode->Next;
    } while (CurrentNode != Head);
}

void CDoubleList::_RemoveMarkedNodes() {
    if (Head == nullptr) {
        return;
    }
    int RemainingCount = _GetCount();
    SNode* CurrentNode = Head;
    while (RemainingCount > 0) {
        SNode* NextNode = CurrentNode->Next;
        if (CurrentNode->bShouldRemove) {
            Remove(CurrentNode);
            if (Head == nullptr) {
                return;
            }
        }
        CurrentNode = NextNode;
        --RemainingCount;
    }
}

int CDoubleList::_GetCount() const {
    if (Head == nullptr) {
        return 0;
    }
    int Count = 0;
    const SNode* CurrentNode = Head;
    do {
        ++Count;
        CurrentNode = CurrentNode->Next;
    } while (CurrentNode != Head);
    return Count;
}

void CDoubleList::_Clear() {
    while (Head != nullptr) {
        Remove(Head);
    }
}
