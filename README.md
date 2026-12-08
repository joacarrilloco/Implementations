# Competitive Programming Implementations

Algorithms and data structures I wrote and used in ICPC contests (two-time ICPC World Finalist; [Codeforces Master](https://codeforces.com/profile/JhonnyZaz)). Written in C++ for speed in contests.

## Contents

**Graphs and flows**
- `Dinics.cpp`: maximum flow with Dinic's algorithm
- `MCMF.cpp`: min-cost max-flow with Dijkstra on reduced costs

**Strings** (`stringsAlgs.cpp`)
- KMP prefix function and pattern search
- Z-function
- Manacher's algorithm (longest palindromes)
- Minimum cyclic rotation
- Suffix array with counting sort

**Data structures**
- `Data Structures/Binary Indexed Tree.cpp`: Fenwick tree
- `Data Structures/Segment Tree.cpp`, `Max Segment Tree.cpp`: segment trees
- `lazyCreationPropagationST.cpp`: dynamic segment tree whose nodes are created and propagated lazily, for very large ranges

**Math**
- `Berlekamp-Massey.cpp`: shortest linear recurrence of a sequence modulo 998244353
