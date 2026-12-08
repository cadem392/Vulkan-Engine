#pragma once

// A tiny dependency-free test helper.
//   CHECK(condition);       // prints FAIL with file:line if false
//   return vke_test::summary();   // at the end of main()

#include <cstdio>

namespace vke_test {

    inline int& failures() {
        static int count = 0;
        return count;
    }

    inline int& checks() {
        static int count = 0;
        return count;
    }

    inline int summary() {
        std::printf("%d/%d checks passed\n", checks() - failures(), checks());
        return failures() == 0 ? 0 : 1;
    }

}

#define CHECK(condition)                                                        \
    do {                                                                        \
        ++vke_test::checks();                                                   \
        if (!(condition)) {                                                     \
            ++vke_test::failures();                                             \
            std::printf("FAIL  %s:%d  %s\n", __FILE__, __LINE__, #condition);   \
        }                                                                       \
    } while (0)
