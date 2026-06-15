#pragma once

#include <cstddef>
#include <deque>

bool IsValidCount(std::size_t _Count);
int ReadValidCount();
std::deque<int> ReadFromKeyboard();
std::deque<int> GenerateRandomValues();
std::deque<int> ReadFromFile();
void AddFiveMiddleElements(std::deque<int>& _Values);
void PrintValues(const std::deque<int>& _Values);
