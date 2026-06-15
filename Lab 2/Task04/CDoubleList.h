#pragma once

class CDoubleList {
public:
    struct SNode {
        int Data;
        SNode* Next;
        SNode* Previous;
        bool bShouldRemove;
    };

    CDoubleList();
    ~CDoubleList();

    void Add(int _Value);
    bool Remove(SNode* _Node);
    void RemoveMatchingNeighbors();
    void Print() const;
    const SNode* GetLastNode() const;

private:
    SNode* Head;

    void _MarkNodesForRemoval();
    void _RemoveMarkedNodes();
    int _GetCount() const;
    void _Clear();
};
