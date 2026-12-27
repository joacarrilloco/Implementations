#pragma once
#include <cassert>
#include <memory>

namespace ds
{

// Segment tree over the positions [l, r]: set one position, query any range.
//
// T      type of the values
// MERGE  joins the results of two neighbouring ranges, left one first
//
// initial is the value of every position that has not been set. For a max tree
// use the lowest possible value, for a min tree the highest one.
template< typename T, T MERGE( const T&, const T& ) >
class SegmentTree
{
public:
  SegmentTree( int _l, int _r, const T &initial = T{} ) : l( _l ), r( _r ), val( initial )
  {
    assert( l <= r );
    if( l == r ) return;

    int mid = l + ( r - l ) / 2;
    left = std::make_unique<SegmentTree>( l, mid, initial );
    right = std::make_unique<SegmentTree>( mid + 1, r, initial );
    val = MERGE( left->val, right->val );
  }

  void set_value( int x, const T &n_val )
  {
    assert( l <= x && x <= r );
    if( l == r )
    {
      val = n_val;
      return;
    }

    int mid = l + ( r - l ) / 2;
    if( x <= mid ) left->set_value( x, n_val );
    else right->set_value( x, n_val );
    val = MERGE( left->val, right->val );
  }

  // Result for the positions [x, y]
  T query( int x, int y ) const
  {
    assert( l <= x && x <= y && y <= r );
    if( l == x && r == y ) return val;

    int mid = l + ( r - l ) / 2;
    if( mid >= y ) return left->query( x, y );
    if( x > mid ) return right->query( x, y );
    return MERGE( left->query( x, mid ), right->query( mid + 1, y ) );
  }

  // Result for the whole tree
  T value() const { return val; }

private:
  std::unique_ptr<SegmentTree> left, right;
  int l, r;
  T val;
};

}  // namespace ds
