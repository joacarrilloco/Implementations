#pragma once

template< typename T, const T MERGE(const T&, const T&) >
struct SegmentTree
{
  int l, r, mid;
  T val;
  std::unique_ptr<SegmentTree<T,MERGE>> left, right;
 
  SegmentTree( int _l, int _r ) : l( _l ), r ( _r )
  {
    mid = ( l + r ) >> 1;
    if( l == r ) 
    {
      val = T();
      return; 
    }
    left = std::make_unique<SegmentTree<T,MERGE>>( l, mid );
    right = std::make_unique<SegmentTree<T,MERGE>>( mid + 1, r );
    val = MERGE( left-> val, right-> val );
  }
 
  void set_value( int x, const T n_val )
  {
    if( l == r )
    {
      val = n_val;
      return;
    }
    ( x <= mid ? left : right ) -> set_value( x, n_val );
    val = MERGE( left-> val, right-> val );
  }
 
  T query( int x, int y )
  {
    if( x == l && y == r )
      return val;
 
    if( y <= mid ) return left->query( x, y );
    if( x > mid ) return right->query( x, y );
    return MERGE( left->query( x, mid ), right ->query( mid + 1, y ) );
  }
};
