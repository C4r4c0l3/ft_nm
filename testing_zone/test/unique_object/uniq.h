// uniq.h  (header installed in two plugins)
#pragma once
#include <iostream>

// an inline variable (C++17) => STB_GNU_UNIQUE
inline int gadget_counter = 0;

inline void bump(const char *tag)
{
    ++gadget_counter;
    std::cout << tag << " sees gadget_counter = "
              << gadget_counter << '\n';
}

