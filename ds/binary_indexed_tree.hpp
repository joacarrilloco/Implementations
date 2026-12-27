#pragma once
#include<vector>
#include<cassert>

namespace ds
{

template< typename T >
class BinaryIndexedTree
{
public:
  BinaryIndexedTree( int _n ) : n( _n )
  {
    assert( n > 0 );
    bit.resize( n + 1 );
    LG = 32 - __builtin_clz( n );
  }

  void add( int x, T del )
  {
    assert( 0 <= x && x < n );
    for( ++x; x < (int) bit.size(); x += x & -x )
      bit[x] += del;
  }

  // Sum of the positions [0, x]. x can be -1, for an empty range
  T query( int x ) const
  {
    assert( -1 <= x && x < n );
    T ans{};
    for( ++x; x; x -= x & -x )
      ans += bit[x];

    return ans;
  }

  T query_range( int l, int r ) const
  {
    assert( 0 <= l && l <= r && r < n );
    return query( r ) - query( l - 1 );
  }

  // First x with query( x ) >= target, or n if there is none.
  // Needs all values to be >= 0
  int lower_bound( T target ) const
  {
    T sum {};
    int x = 0;
    for( int l = LG; l >= 0; --l )
    {
      int y = x + ( 1 << l );
      if( y < (int) bit.size() && sum + bit[y] < target )
      {
        x = y;
        sum += bit[x];
      }
    }
    return x;
  }

private:
  int n, LG;
  std::vector< T > bit;
};

}  // namespace ds
