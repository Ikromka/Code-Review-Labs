#pragma once

#include "CNode.h"

class CStack {
public:
    CStack();
    ~CStack();

    void Push(int _Data);
    bool Pop(int& _Data);
    void Show() const;
    void ShowAddress() const;
    bool IsEmpty() const;

private:
    CNode* Top;

    void _Clear();
};
