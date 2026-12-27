# Competitive Programming Implementations

Algorithms and data structures I wrote and used in ICPC contests (two-time ICPC World Finalist; [Codeforces Master](https://codeforces.com/profile/JhonnyZaz)). Written in C++ for speed in contests.

## Contents

**Data structures** (`ds/`)
- `segment_tree.hpp`: segment tree with any merge function (sum, max, min, ...), set a position and query a range
- `lazy_segment_tree.hpp`: segment tree with range updates, whose nodes are created and propagated lazily, for very large ranges
- `binary_indexed_tree.hpp`: Fenwick tree, add to a position, sum a range and find where the running total reaches a target

**Graphs and flows** (`graphs/`)
- `dinic.hpp`: maximum flow with Dinic's algorithm
- `mcmf.hpp`: min-cost max-flow with Dijkstra on reduced costs

**Strings** (`strings/string_algs.hpp`)
- KMP prefix function and pattern search
- Z-function
- Manacher's algorithm (longest palindromes)
- Minimum cyclic rotation
- Suffix array with counting sort

**Math** (`math/`)
- `berlekamp_massey.hpp`: shortest linear recurrence of a sequence modulo 998244353

## Usage

The headers in `ds/` are self-contained C++17 headers: include them, or paste them into a single-file submission. Everything is in `namespace ds`; in a contest you can add `using namespace ds;`.

The functions you pass to the trees can be plain functions, or lambdas and objects like `std::ranges::max` and `std::plus{}`, which need C++20 as in this example:

```cpp
#include <algorithm>
#include <iostream>
#include <limits>
#include "ds/segment_tree.hpp"

int main()
{
  ds::SegmentTree<int, std::ranges::max> t( 0, 3, std::numeric_limits<int>::lowest() );
  t.set_value( 1, -5 );
  t.set_value( 3, -2 );
  std::cout << t.query( 0, 2 ) << "\n";   // -5
}
```

```cpp
#include <iostream>
#include "ds/binary_indexed_tree.hpp"

int main()
{
  ds::BinaryIndexedTree<long long> t( 5 );       // positions 0 to 4
  t.add( 0, 2 );
  t.add( 2, 3 );
  std::cout << t.query_range( 1, 4 ) << "\n"; // 3
  std::cout << t.lower_bound( 5 ) << "\n";    // 2: the total reaches 5 there
}
```

The files in `tests/` have more examples. The other files are contest snippets that I am still turning into reusable headers.

## Tests

```
make test
```

This needs `make` and a `g++` with C++20. It builds and runs every `tests/*_test.cpp`, which compare each structure with a brute-force version on random inputs.
