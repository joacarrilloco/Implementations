#include "../ds/segment_tree.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

long long add( const long long &a, const long long &b ) { return a + b; }
int max_merge( const int &a, const int &b ) { return std::max( a, b ); }
int min_merge( const int &a, const int &b ) { return std::min( a, b ); }
std::string join( const std::string &a, const std::string &b ) { return a + b; }

using SumTree = ds::SegmentTree<long long, add>;
using MaxTree = ds::SegmentTree<int, max_merge>;
using MinTree = ds::SegmentTree<int, min_merge>;
using JoinTree = ds::SegmentTree<std::string, join>;

const int LOWEST = std::numeric_limits<int>::lowest();
const int HIGHEST = std::numeric_limits<int>::max();

void test_examples()
{
  SumTree sum( 0, 3 );
  sum.set_value( 0, 5 );
  sum.set_value( 2, 7 );   // 5 0 7 0
  assert( sum.value() == 12 );
  assert( sum.query( 1, 3 ) == 7 );
  sum.set_value( 2, 1 );   // 5 0 1 0
  assert( sum.query( 0, 2 ) == 6 );

  MaxTree max( 0, 3, LOWEST );
  max.set_value( 1, -5 );
  max.set_value( 3, -2 );
  assert( max.query( 0, 2 ) == -5 );
  assert( max.value() == -2 );

  JoinTree text( 0, 2 );   // the order matters here
  text.set_value( 2, "c" );
  text.set_value( 0, "a" );
  text.set_value( 1, "b" );
  assert( text.value() == "abc" );
  assert( text.query( 1, 2 ) == "bc" );
}

// MERGE from the standard library, or as a lambda
void test_cpp20_merges()
{
  ds::SegmentTree<int, std::ranges::max> max( 0, 3, LOWEST );
  max.set_value( 1, -5 );
  max.set_value( 3, -2 );
  assert( max.query( 0, 2 ) == -5 );

  ds::SegmentTree<int, std::plus{}> sum( 0, 3 );
  sum.set_value( 1, 5 );
  sum.set_value( 2, 7 );
  assert( sum.query( 0, 1 ) == 5 );
  assert( sum.value() == 12 );

  ds::SegmentTree<int, []( int a, int b ) { return a ^ b; }> xors( 0, 3 );
  xors.set_value( 0, 6 );
  xors.set_value( 3, 3 );
  assert( xors.value() == 5 );
}

void test_edge_cases()
{
  SumTree single( 7, 7 );
  single.set_value( 7, -2 );
  assert( single.query( 7, 7 ) == -2 );

  // positions that were never set must not count as 0
  MinTree min( 0, 3, HIGHEST );
  min.set_value( 0, 5 );
  assert( min.value() == 5 );
  assert( min.query( 1, 3 ) == HIGHEST );

  // every position starts at the initial value
  SumTree ones( 1, 10, 1 );
  assert( ones.query( 3, 6 ) == 4 );

  // l + r would overflow an int here
  SumTree high( 2000000000, 2000000010 );
  high.set_value( 2000000009, 4 );
  assert( high.query( 2000000005, 2000000010 ) == 4 );
}

void test_against_brute_force()
{
  std::mt19937 rng( 1 );   // fixed seed: the same test every run
  for( int it = 0; it < 2000; ++it )
  {
    int n = 1 + rng() % 20;
    int first = int( rng() % 41 ) - 20;   // positions can be negative
    SumTree sum( first, first + n - 1 );
    MaxTree max( first, first + n - 1, LOWEST );
    MinTree min( first, first + n - 1, HIGHEST );
    JoinTree text( first, first + n - 1 );
    std::vector<long long> sums( n );
    std::vector<int> maxs( n, LOWEST ), mins( n, HIGHEST );
    std::vector<std::string> texts( n );

    for( int q = 0; q < 30; ++q )
    {
      int p = rng() % n;
      int v = int( rng() % 201 ) - 100;
      std::string s( 1, char( 'a' + rng() % 26 ) );
      sums[p] = maxs[p] = mins[p] = v;
      texts[p] = s;
      sum.set_value( first + p, v );
      max.set_value( first + p, v );
      min.set_value( first + p, v );
      text.set_value( first + p, s );

      int x = rng() % n, y = rng() % n;
      if( x > y ) std::swap( x, y );
      int a = first + x, b = first + y;
      assert( sum.query( a, b ) == std::accumulate( &sums[x], &sums[y] + 1, 0LL ) );
      assert( max.query( a, b ) == *std::max_element( &maxs[x], &maxs[y] + 1 ) );
      assert( min.query( a, b ) == *std::min_element( &mins[x], &mins[y] + 1 ) );
      assert( text.query( a, b ) == std::accumulate( &texts[x], &texts[y] + 1, std::string() ) );
      assert( sum.value() == std::accumulate( sums.begin(), sums.end(), 0LL ) );
    }
  }
}

int main()
{
  test_examples();
  test_cpp20_merges();
  test_edge_cases();
  test_against_brute_force();
  std::cout << "segment_tree: ok\n";
}
