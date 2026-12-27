#include "../ds/binary_indexed_tree.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

void test_examples()
{
  ds::BinaryIndexedTree<int> t( 5 );
  t.add( 0, 2 );
  t.add( 2, 3 );
  t.add( 3, 1 );
  t.add( 4, 4 );   // 2 0 3 1 4, running totals 2 2 5 6 10
  assert( t.query( 2 ) == 5 );
  assert( t.query( 4 ) == 10 );
  assert( t.query_range( 1, 3 ) == 4 );

  assert( t.lower_bound( 2 ) == 0 );
  assert( t.lower_bound( 3 ) == 2 );
  assert( t.lower_bound( 10 ) == 4 );
  assert( t.lower_bound( 11 ) == 5 );   // never reached
}

void test_edge_cases()
{
  ds::BinaryIndexedTree<long long> single( 1 );
  assert( single.lower_bound( 1 ) == 1 );
  single.add( 0, 3000000000LL );   // does not fit in an int
  assert( single.query( 0 ) == 3000000000LL );
  assert( single.query( -1 ) == 0 );   // empty range
  assert( single.lower_bound( 3000000000LL ) == 0 );

  ds::BinaryIndexedTree<double> decimals( 4 );
  decimals.add( 0, 0.5 );
  decimals.add( 1, 0.25 );
  assert( decimals.query_range( 0, 3 ) == 0.75 );

  const int n = 3000000;
  ds::BinaryIndexedTree<int> large( n );
  for( int i = 0; i < n; ++i ) large.add( i, 1 );
  assert( large.query( n - 1 ) == n );
  assert( large.lower_bound( 2900000 ) == 2899999 );
}

void test_against_brute_force()
{
  std::mt19937 rng( 1 );   // fixed seed: the same test every run
  for( int it = 0; it < 2000; ++it )
  {
    int n = 1 + rng() % 40;
    ds::BinaryIndexedTree<long long> any( n ), positive( n );
    std::vector<long long> a( n ), b( n ), totals( n );

    for( int q = 0; q < 30; ++q )
    {
      int p = rng() % n;
      int v = int( rng() % 201 ) - 100;
      a[p] += v;
      any.add( p, v );

      int x = rng() % n, y = rng() % n;
      if( x > y ) std::swap( x, y );
      assert( any.query( y ) == std::accumulate( a.begin(), a.begin() + y + 1, 0LL ) );
      assert( any.query_range( x, y ) == std::accumulate( a.begin() + x, a.begin() + y + 1, 0LL ) );

      // lower_bound needs values >= 0
      v = rng() % 4;
      b[p] += v;
      positive.add( p, v );
      std::partial_sum( b.begin(), b.end(), totals.begin() );
      long long target = int( rng() % ( totals.back() + 5 ) ) - 2;
      assert( positive.lower_bound( target ) ==
              std::lower_bound( totals.begin(), totals.end(), target ) - totals.begin() );
    }
  }
}

int main()
{
  test_examples();
  test_edge_cases();
  test_against_brute_force();
  std::cout << "binary_indexed_tree: ok\n";
}
