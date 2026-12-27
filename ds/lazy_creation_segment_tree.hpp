#pragma once
#include <memory>

struct LazyCreationSegmentTree
{
  std::unique_ptr<LazyCreationSegmentTree> left, right;
  int val = 0, l, r;
  bool prop = false;

  LazyCreationSegmentTree(int _l, int _r) : l ( _l ), r ( _r )
  {
  }

  void propagate()
  {
    if( prop )
    {
      val = ( r - l + 1 ) - val;
      if( l != r ) 
      {
        auto mid = l + ( r - l ) / 2;
        if( !left ) left = std::make_unique<LazyCreationSegmentTree>( l, mid );
        if( !right ) right = std::make_unique<LazyCreationSegmentTree>( mid + 1, r );
        left->prop^=1, right->prop^=1;
      }
      prop = false;
    }
  }

  void update( int x, int y )
  {

		auto mid = l + ( r - l ) / 2;

    if( l != r && !left ) left = std::make_unique<LazyCreationSegmentTree>( l, mid );
    if( l != r && !right ) right = std::make_unique<LazyCreationSegmentTree>( mid + 1, r );
    
    propagate();

    if( l == x && r == y )
    {
      prop = !prop;
      propagate();
      return; 
    }

    if( mid >= y ) left->update( x, y );
    else if( x > mid ) right->update( x, y );
    else left->update( x, mid ), right->update( mid + 1, y );

    left->propagate(), right->propagate();
    val = (left->val) + (right->val);

    if( left->val == 0 ) left.reset();
    if( right-> val == 0 ) right.reset();
  }

};
