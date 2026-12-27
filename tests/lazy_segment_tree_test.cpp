#include "../ds/lazy_segment_tree.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

// Sum tree: update adds u to every position, value() is the total.
long long sum_prop_v( long long val, long long add, int len ) { return val + add * len; }
long long add( long long a, long long b ) { return a + b; }
using SumTree = ds::LazySegmentTree<long long, long long, sum_prop_v, add, add>;

// Max tree: update adds u to every position, value() is the maximum.
long long max_prop_v( long long val, long long add, int ) { return val + add; }
long long max_merge( long long a, long long b ) { return std::max( a, b ); }
using MaxTree = ds::LazySegmentTree<long long, long long, max_prop_v, add, max_merge>;

// Flip tree: update flips 0s and 1s, value() is how many 1s there are.
int flip_prop_v( int val, bool, int len ) { return len - val; }
bool flip_prop_p( bool a, bool b ) { return a != b; }
int count_merge( int a, int b ) { return a + b; }
using FlipTree = ds::LazySegmentTree<int, bool, flip_prop_v, flip_prop_p, count_merge>;

void test_examples()
{
  SumTree sum( 0, 3 );
  assert( sum.value() == 0 );
  sum.update( 0, 2, 5 );   // 5 5 5 0
  assert( sum.value() == 15 );

  MaxTree max( 0, 3 );
  max.update( 0, 2, 5 );   // 5 5 5 0
  max.update( 2, 3, 4 );   // 5 5 9 4
  assert( max.value() == 9 );

  FlipTree flip( 0, 7 );
  flip.update( 1, 4, true );   // 0 1 1 1 1 0 0 0
  flip.update( 3, 5, true );   // 0 1 1 0 0 1 0 0
  assert( flip.value() == 3 );
}

// The same trees with the standard library and lambdas
void test_cpp20_functions()
{
  ds::LazySegmentTree<long long, long long,
    []( long long val, long long add, int len ) { return val + add * len; },
    std::plus{}, std::plus{}> sum( 0, 3 );
  sum.update( 0, 2, 5 );   // 5 5 5 0
  sum.update( 2, 3, 4 );   // 5 5 9 4
  assert( sum.value() == 23 );

  ds::LazySegmentTree<long long, long long,
    []( long long val, long long add, int ) { return val + add; },
    std::plus{}, std::ranges::max> max( 0, 3 );
  max.update( 0, 2, 5 );
  max.update( 2, 3, 4 );
  assert( max.value() == 9 );
}

void test_edge_cases()
{
  SumTree single( 7, 7 );
  single.update( 7, 7, -2 );
  assert( single.value() == -2 );

  // l + r would overflow an int here
  SumTree large( 0, 2000000000 );
  large.update( 1500000000, 1500000001, 1 );
  large.update( 5, 1999999999, 3 );
  assert( large.value() == 5999999987LL );
}

void test_against_brute_force()
{
  std::mt19937 rng( 1 );   // fixed seed: the same test every run
  for( int it = 0; it < 2000; ++it )
  {
    int n = 1 + rng() % 20;
    int first = int( rng() % 41 ) - 20;   // positions can be negative
    SumTree sum( first, first + n - 1 );
    MaxTree max( first, first + n - 1 );
    FlipTree flip( first, first + n - 1 );
    std::vector<long long> added( n );
    std::vector<int> bits( n );

    for( int q = 0; q < 30; ++q )
    {
      int x = rng() % n, y = rng() % n;
      if( x > y ) std::swap( x, y );
      int u = int( rng() % 21 ) - 10;

      for( int i = x; i <= y; ++i )
      {
        added[i] += u;
        bits[i] ^= 1;
      }
      sum.update( first + x, first + y, u );
      max.update( first + x, first + y, u );
      flip.update( first + x, first + y, true );

      assert( sum.value() == std::accumulate( added.begin(), added.end(), 0LL ) );
      assert( max.value() == *std::max_element( added.begin(), added.end() ) );
      assert( flip.value() == std::accumulate( bits.begin(), bits.end(), 0 ) );
    }
  }
}

int main()
{
  test_examples();
  test_cpp20_functions();
  test_edge_cases();
  test_against_brute_force();
  std::cout << "lazy_segment_tree: ok\n";
}
