#pragma once
#include <memory>
#include <cassert>

template<typename T, typename P, T PROP_V( T, P, int ), P PROP_P( P, P ), T MERGE( T, T )>
class LazyCreationSegmentTree
{
public:
  LazyCreationSegmentTree(int _l, int _r) : l ( _l ), r ( _r )
  {
  }

  void update( int x, int y, P u )
  {
		assert( l <= x && x <= y && y <= r );
    int mid = l + ( r - l ) / 2;

    if( l != r && !left ) left = std::make_unique<LazyCreationSegmentTree>( l, mid );
    if( l != r && !right ) right = std::make_unique<LazyCreationSegmentTree>( mid + 1, r );
    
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

    left->propagate(), right->propagate();
		val = MERGE( left->val, right->val );
  }

	T value() const { return val; };
	
private:
	std::unique_ptr<LazyCreationSegmentTree> left, right;
	T val{};
	P prop{};
	int l, r;

  void propagate()
  {
    if( prop != P{} )
    {
			val = PROP_V( val, prop, r - l + 1 );
      if( l != r ) 
      {
        int mid = l + ( r - l ) / 2;
        if( !left ) left = std::make_unique<LazyCreationSegmentTree>( l, mid );
        if( !right ) right = std::make_unique<LazyCreationSegmentTree>( mid + 1, r );
				left->prop = PROP_P( left->prop, prop );
				right->prop = PROP_P( right->prop, prop );
      }
      prop = P{};
    }
  }
};
