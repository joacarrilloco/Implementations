#pragma once
#include <cassert>
#include <memory>

namespace ds
{

// Segment tree over the positions [l, r]: update a whole range at once.
// Nodes are created only when an update reaches them, so the range can have
// billions of positions.
//
// T       type of the values
// P       type of an update that is still pending; P{} means "nothing pending"
// PROP_V  ( val, prop, len ) new value of a range of len positions after prop
// PROP_P  ( older, newer )   one update that does the same as both, in order
// MERGE   joins the values of two neighbouring ranges, left one first
//
// Every range starts as T{}, so MERGE( T{}, T{} ) must be T{}.
//
// Example, add to a range and read the total:
//   PROP_V = val + prop * len,  PROP_P = older + newer,  MERGE = left + right
template<typename T, typename P, T PROP_V( T, P, int ), P PROP_P( P, P ), T MERGE( T, T )>
class LazySegmentTree
{
public:
  LazySegmentTree(int _l, int _r) : l ( _l ), r ( _r )
  {
  }

  // Applies u to the positions [x, y]
  void update( int x, int y, P u )
  {
    assert( l <= x && x <= y && y <= r );
    int mid = l + ( r - l ) / 2;

    if( l != r && !left ) left = std::make_unique<LazySegmentTree>( l, mid );
    if( l != r && !right ) right = std::make_unique<LazySegmentTree>( mid + 1, r );

    propagate();

    if( l == x && r == y )
    {
      prop = PROP_P( prop, u );
      propagate();
      return;
    }

    if( mid >= y ) left->update( x, y, u );
    else if( x > mid ) right->update( x, y, u );
    else left->update( x, mid, u ), right->update( mid + 1, y, u );

    // MERGE needs both children up to date
    left->propagate(), right->propagate();
    val = MERGE( left->val, right->val );
  }

  // Result for the whole tree
  T value() const { return val; }

private:
  std::unique_ptr<LazySegmentTree> left, right;
  T val{};
  P prop{};   // not applied to val yet
  int l, r;

  // Applies the pending update to val and leaves it pending in the children
  void propagate()
  {
    if( prop != P{} )
    {
      val = PROP_V( val, prop, r - l + 1 );
      if( l != r )
      {
        int mid = l + ( r - l ) / 2;
        if( !left ) left = std::make_unique<LazySegmentTree>( l, mid );
        if( !right ) right = std::make_unique<LazySegmentTree>( mid + 1, r );
        left->prop = PROP_P( left->prop, prop );
        right->prop = PROP_P( right->prop, prop );
      }
      prop = P{};
    }
  }
};

}  // namespace ds
