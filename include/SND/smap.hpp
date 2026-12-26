#ifndef SND_SMAP_HPP
#define SND_SMAP_HPP

#include <new.h>

extern "C" void *usnd_malloc(unsigned int uiSize);
extern "C" void usnd_free(void *pvPtr);
extern "C" void *usnd_memset(void *pv_Dest, int iValue, unsigned int uiSize);

namespace _STL
{
template <class _Tp> inline void destroy(_Tp *__p) { __p->~_Tp(); }
}

namespace usnd
{
struct sTreeLink
{
    unsigned char m_eColor;
    sTreeLink    *m_poParent;
    sTreeLink    *m_poLeft;
    sTreeLink    *m_poRight;
};

enum
{
    _Red = 0,
    _Black = 1
};

inline sTreeLink *_S_minimum(sTreeLink *__x)
{
    while (__x->m_poLeft != 0)
        __x = __x->m_poLeft;
    return __x;
}

inline sTreeLink *_S_maximum(sTreeLink *__x)
{
    while (__x->m_poRight != 0)
        __x = __x->m_poRight;
    return __x;
}

inline void
_Rb_tree_rotate_left(sTreeLink* __x, sTreeLink*& __root)
{
  sTreeLink* __y = __x->m_poRight;
  __x->m_poRight = __y->m_poLeft;
  if (__y->m_poLeft !=0)
    __y->m_poLeft->m_poParent = __x;
  __y->m_poParent = __x->m_poParent;

  if (__x == __root)
    __root = __y;
  else if (__x == __x->m_poParent->m_poLeft)
    __x->m_poParent->m_poLeft = __y;
  else
    __x->m_poParent->m_poRight = __y;
  __y->m_poLeft = __x;
  __x->m_poParent = __y;
}

inline void
_Rb_tree_rotate_right(sTreeLink* __x, sTreeLink*& __root)
{
  sTreeLink* __y = __x->m_poLeft;
  __x->m_poLeft = __y->m_poRight;
  if (__y->m_poRight != 0)
    __y->m_poRight->m_poParent = __x;
  __y->m_poParent = __x->m_poParent;

  if (__x == __root)
    __root = __y;
  else if (__x == __x->m_poParent->m_poRight)
    __x->m_poParent->m_poRight = __y;
  else
    __x->m_poParent->m_poLeft = __y;
  __y->m_poRight = __x;
  __x->m_poParent = __y;
}

inline void
_Rb_tree_rebalance(sTreeLink* __x,
    sTreeLink*& __root)
{
  __x->m_eColor = _Red;
  while (__x != __root && __x->m_poParent->m_eColor == _Red) {
    if (__x->m_poParent == __x->m_poParent->m_poParent->m_poLeft) {
      sTreeLink* __y = __x->m_poParent->m_poParent->m_poRight;
      if (__y && __y->m_eColor == _Red) {
        __x->m_poParent->m_eColor = _Black;
        __y->m_eColor = _Black;
        __x->m_poParent->m_poParent->m_eColor = _Red;
        __x = __x->m_poParent->m_poParent;
      }
      else {
        if (__x == __x->m_poParent->m_poRight) {
          __x = __x->m_poParent;
          _Rb_tree_rotate_left(__x, __root);
        }
        __x->m_poParent->m_eColor = _Black;
        __x->m_poParent->m_poParent->m_eColor = _Red;
        _Rb_tree_rotate_right(__x->m_poParent->m_poParent, __root);
      }
    }
    else {
      sTreeLink* __y = __x->m_poParent->m_poParent->m_poLeft;
      if (__y && __y->m_eColor == _Red) {
        __x->m_poParent->m_eColor = _Black;
        __y->m_eColor = _Black;
        __x->m_poParent->m_poParent->m_eColor = _Red;
        __x = __x->m_poParent->m_poParent;
      }
      else {
        if (__x == __x->m_poParent->m_poLeft) {
          __x = __x->m_poParent;
          _Rb_tree_rotate_right(__x, __root);
        }
        __x->m_poParent->m_eColor = _Black;
        __x->m_poParent->m_poParent->m_eColor = _Red;
        _Rb_tree_rotate_left(__x->m_poParent->m_poParent, __root);
      }
    }
  }
  __root->m_eColor = _Black;
}

inline sTreeLink*
_Rb_tree_rebalance_for_erase(sTreeLink* __z,
    sTreeLink*& __root,
    sTreeLink*& __leftmost,
    sTreeLink*& __rightmost)
{
  sTreeLink* __y = __z;
  sTreeLink* __x = 0;
  sTreeLink* __x_parent = 0;
  if (__y->m_poLeft == 0)
    __x = __y->m_poRight;
  else
    if (__y->m_poRight == 0)
      __x = __y->m_poLeft;
    else {
      __y = __y->m_poRight;
      while (__y->m_poLeft != 0)
        __y = __y->m_poLeft;
      __x = __y->m_poRight;
    }
  if (__y != __z) {
    __z->m_poLeft->m_poParent = __y;
    __y->m_poLeft = __z->m_poLeft;
    if (__y != __z->m_poRight) {
      __x_parent = __y->m_poParent;
      if (__x) __x->m_poParent = __y->m_poParent;
      __y->m_poParent->m_poLeft = __x;
      __y->m_poRight = __z->m_poRight;
      __z->m_poRight->m_poParent = __y;
    }
    else
      __x_parent = __y;
    if (__root == __z)
      __root = __y;
    else if (__z->m_poParent->m_poLeft == __z)
      __z->m_poParent->m_poLeft = __y;
    else
      __z->m_poParent->m_poRight = __y;
    __y->m_poParent = __z->m_poParent;
    unsigned char __c = __y->m_eColor;
    __y->m_eColor = __z->m_eColor;
    __z->m_eColor = __c;
    __y = __z;

  }
  else {
    __x_parent = __y->m_poParent;
    if (__x) __x->m_poParent = __y->m_poParent;
    if (__root == __z)
      __root = __x;
    else
      if (__z->m_poParent->m_poLeft == __z)
        __z->m_poParent->m_poLeft = __x;
      else
        __z->m_poParent->m_poRight = __x;
    if (__leftmost == __z)
      if (__z->m_poRight == 0)
        __leftmost = __z->m_poParent;

      else
        __leftmost = _S_minimum(__x);
    if (__rightmost == __z)
      if (__z->m_poLeft == 0)
        __rightmost = __z->m_poParent;

      else
        __rightmost = _S_maximum(__x);
  }
  if (__y->m_eColor != _Red) {
    while (__x != __root && (__x == 0 || __x->m_eColor == _Black))
      if (__x == __x_parent->m_poLeft) {
        sTreeLink* __w = __x_parent->m_poRight;
        if (__w->m_eColor == _Red) {
          __w->m_eColor = _Black;
          __x_parent->m_eColor = _Red;
          _Rb_tree_rotate_left(__x_parent, __root);
          __w = __x_parent->m_poRight;
        }
        if ((__w->m_poLeft == 0 ||
             __w->m_poLeft->m_eColor == _Black) &&
            (__w->m_poRight == 0 ||
             __w->m_poRight->m_eColor == _Black)) {
          __w->m_eColor = _Red;
          __x = __x_parent;
          __x_parent = __x_parent->m_poParent;
        } else {
          if (__w->m_poRight == 0 ||
              __w->m_poRight->m_eColor == _Black) {
            if (__w->m_poLeft) __w->m_poLeft->m_eColor = _Black;
            __w->m_eColor = _Red;
            _Rb_tree_rotate_right(__w, __root);
            __w = __x_parent->m_poRight;
          }
          __w->m_eColor = __x_parent->m_eColor;
          __x_parent->m_eColor = _Black;
          if (__w->m_poRight) __w->m_poRight->m_eColor = _Black;
          _Rb_tree_rotate_left(__x_parent, __root);
          break;
        }
      } else {
        sTreeLink* __w = __x_parent->m_poLeft;
        if (__w->m_eColor == _Red) {
          __w->m_eColor = _Black;
          __x_parent->m_eColor = _Red;
          _Rb_tree_rotate_right(__x_parent, __root);
          __w = __x_parent->m_poLeft;
        }
        if ((__w->m_poRight == 0 ||
             __w->m_poRight->m_eColor == _Black) &&
            (__w->m_poLeft == 0 ||
             __w->m_poLeft->m_eColor == _Black)) {
          __w->m_eColor = _Red;
          __x = __x_parent;
          __x_parent = __x_parent->m_poParent;
        } else {
          if (__w->m_poLeft == 0 ||
              __w->m_poLeft->m_eColor == _Black) {
            if (__w->m_poRight) __w->m_poRight->m_eColor = _Black;
            __w->m_eColor = _Red;
            _Rb_tree_rotate_left(__w, __root);
            __w = __x_parent->m_poLeft;
          }
          __w->m_eColor = __x_parent->m_eColor;
          __x_parent->m_eColor = _Black;
          if (__w->m_poLeft) __w->m_poLeft->m_eColor = _Black;
          _Rb_tree_rotate_right(__x_parent, __root);
          break;
        }
      }
    if (__x) __x->m_eColor = _Black;
  }
  return __y;
}

template <int iInst> struct smalloc_alloc
{
    static void *allocate(unsigned int uiSize, const void * = 0) { return uiSize != 0 ? usnd_malloc(uiSize) : 0; }
    static void deallocate(void *pvPtr, unsigned int uiSize) { usnd_free(pvPtr); }
};

typedef smalloc_alloc<0> salloc;

template <class T1, class T2> inline void _Construct(T1 *poPtr, const T2 &ro_Value) { ::new (poPtr) T1(ro_Value); }
template <class T1, class T2> inline void construct(T1 *poPtr, const T2 &ro_Value) { _Construct(poPtr, ro_Value); }

template <class T> struct sallocator
{
    sallocator(void) {}
    sallocator(const sallocator<T> &) {}
    ~sallocator() {}
    static T *allocate(unsigned int uiCount, const void * = 0) { return uiCount != 0 ? (T *)salloc::allocate(uiCount * sizeof(T)) : 0; }
    static void deallocate(T *poPtr, unsigned int uiCount)
    {
        if (uiCount != 0)
            salloc::deallocate(poPtr, uiCount * sizeof(T));
    }
    static void destroy(T *poPtr) { _STL::destroy(poPtr); }
};

template <class T> struct less
{
    bool operator()(const T &ro_Left, const T &ro_Right) const { return ro_Left < ro_Right; }
};

template <class T1, class T2> struct spair
{
    spair(void) {}
    spair(const T1 &ro_First, const T2 &ro_Second) : first(ro_First), second(ro_Second) {}
    T1 first;
    T2 second;
};

struct iterator_base
{
    void _Inc(void)
    {
        if (_Ptr->m_poRight != 0)
        {
            _Ptr = _Ptr->m_poRight;
            while (_Ptr->m_poLeft != 0)
                _Ptr = _Ptr->m_poLeft;
        }
        else
        {
            sTreeLink *po_Up = _Ptr->m_poParent;
            while (_Ptr == po_Up->m_poRight)
            {
                _Ptr = po_Up;
                po_Up = po_Up->m_poParent;
            }
            if (_Ptr->m_poRight != po_Up)
                _Ptr = po_Up;
        }
    }
    void _Dec(void)
    {
        if (_Ptr->m_eColor == 0 && _Ptr->m_poParent->m_poParent == _Ptr)
            _Ptr = _Ptr->m_poRight;
        else if (_Ptr->m_poLeft != 0)
        {
            sTreeLink *po_Down = _Ptr->m_poLeft;
            while (po_Down->m_poRight != 0)
                po_Down = po_Down->m_poRight;
            _Ptr = po_Down;
        }
        else
        {
            sTreeLink *po_Up = _Ptr->m_poParent;
            while (_Ptr == po_Up->m_poLeft)
            {
                _Ptr = po_Up;
                po_Up = po_Up->m_poParent;
            }
            _Ptr = po_Up;
        }
    }
    sTreeLink *_Ptr;
};

template <class V> struct sTreeNode : public sTreeLink
{
    V m_oValue;
};

struct bidirectional_iterator_tag
{
};

template <class IT> inline void _Distance2(IT o_First, IT o_Last, unsigned int &ro_uiCount, bidirectional_iterator_tag)
{
    while (o_First != o_Last)
    {
        ++o_First;
        ++ro_uiCount;
    }
}

template <class IT> inline void _Distance(IT o_First, IT o_Last, unsigned int &ro_uiCount)
{
    _Distance2(o_First, o_Last, ro_uiCount, bidirectional_iterator_tag());
}

template <class V> struct stree_base
{
    stree_base(const sallocator<V> &ro_Alloc) : _HeadLink(0) { _HeadLink = _M_get_node(); }
    sTreeNode<V> *_M_get_node(void) { return sallocator< sTreeNode<V> >::allocate(1); }
    sallocator<V> get_allocator(void) const { return sallocator<V>(); }
    void _M_put_node(sTreeNode<V> *po_Node) { sallocator< sTreeNode<V> >::deallocate(po_Node, 1); }
    ~stree_base() { _M_put_node(_HeadLink); }
    sTreeNode<V> *_HeadLink;
};

template <class K, class V, class KFN, class CMP> struct stree : protected stree_base<V>
{
    typedef sTreeNode<V> Node;
    struct iterator : public iterator_base
    {
        iterator(void) {}
        iterator(Node *po_Node) { _Ptr = po_Node; }
        iterator(const iterator &ro_It) { _Ptr = ro_It._Ptr; }
        V &operator*(void) const { return ((Node *)_Ptr)->m_oValue; }
        iterator &operator++(void) { _Inc(); return *this; }
        iterator operator++(int) { iterator o_Old = *this; _Inc(); return o_Old; }
        iterator &operator--(void) { _Dec(); return *this; }
        bool operator==(const iterator &ro_It) const { return _Ptr == ro_It._Ptr; }
        bool operator!=(const iterator &ro_It) const { return _Ptr != ro_It._Ptr; }
    };
    struct const_iterator : public iterator_base
    {
        const_iterator(void) {}
        const_iterator(Node *po_Node) { _Ptr = po_Node; }
        const_iterator(const iterator &ro_It) { _Ptr = ro_It._Ptr; }
        const V &operator*(void) const { return ((Node *)_Ptr)->m_oValue; }
        const_iterator &operator++(void) { _Inc(); return *this; }
        const_iterator operator++(int) { const_iterator o_Old = *this; _Inc(); return o_Old; }
        bool operator==(const const_iterator &ro_It) const { return _Ptr == ro_It._Ptr; }
        bool operator!=(const const_iterator &ro_It) const { return _Ptr != ro_It._Ptr; }
    };
    explicit stree(const CMP &ro_Pred) : stree_base<V>(sallocator<V>()), _Size(0), key_compare(ro_Pred) { _M_empty_initialize(); }
    stree(const CMP &ro_Pred, const sallocator<V> &ro_Alloc) : stree_base<V>(ro_Alloc), _Size(0), key_compare(ro_Pred) { _M_empty_initialize(); }
    Node *&_M_root(void) const { return (Node *&)_HeadLink->m_poParent; }
    Node *&_M_leftmost(void) const { return (Node *&)_HeadLink->m_poLeft; }
    Node *&_M_rightmost(void) const { return (Node *&)_HeadLink->m_poRight; }
    void _M_empty_initialize(void)
    {
        _S_color(_HeadLink) = _Red;
        _M_root() = 0;
        _M_leftmost() = _HeadLink;
        _M_rightmost() = _HeadLink;
    }
    stree(void) : stree_base<V>(sallocator<V>()), _Size(0), key_compare(CMP()) { _M_empty_initialize(); }
    stree(const stree<K, V, KFN, CMP> &ro_Tree) : stree_base<V>(ro_Tree.get_allocator()), _Size(0), key_compare(ro_Tree.key_compare)
    {
        if (ro_Tree._M_root() == 0)
            _M_empty_initialize();
        else
        {
            _S_color(_HeadLink) = _Red;
            _M_root() = _Copy(ro_Tree._M_root(), _HeadLink);
            _M_leftmost() = _S_minimum(_M_root());
            _M_rightmost() = _S_maximum(_M_root());
        }
        _Size = ro_Tree._Size;
    }
    stree<K, V, KFN, CMP> &operator=(const stree<K, V, KFN, CMP> &ro_Tree)
    {
        if (this != &ro_Tree)
        {
            clear();
            _Size = 0;
            key_compare = ro_Tree.key_compare;
            if (ro_Tree._M_root() == 0)
            {
                _M_root() = 0;
                _M_leftmost() = _HeadLink;
                _M_rightmost() = _HeadLink;
            }
            else
            {
                _M_root() = _Copy(ro_Tree._M_root(), _HeadLink);
                _M_leftmost() = _S_minimum(_M_root());
                _M_rightmost() = _S_maximum(_M_root());
                _Size = ro_Tree._Size;
            }
        }
        return *this;
    }
    sallocator<V> get_allocator(void) const { return stree_base<V>::get_allocator(); }
    Node *_M_clone_node(Node *po_Node)
    {
        Node *po_New = _M_create_node(po_Node->m_oValue);

        po_New->m_eColor = po_Node->m_eColor;
        po_New->m_poLeft = 0;
        po_New->m_poRight = 0;
        return po_New;
    }
    Node *_Copy(Node *po_X, Node *po_Up)
    {
        Node *po_Top = _M_clone_node(po_X);

        po_Top->m_poParent = po_Up;
        try
        {
            if (po_X->m_poRight != 0)
                po_Top->m_poRight = _Copy(_S_right(po_X), po_Top);
            po_Up = po_Top;
            po_X = _S_left(po_X);
            while (po_X != 0)
            {
                Node *po_New = _M_clone_node(po_X);

                po_Up->m_poLeft = po_New;
                po_New->m_poParent = po_Up;
                if (po_X->m_poRight != 0)
                    po_New->m_poRight = _Copy(_S_right(po_X), po_New);
                po_Up = po_New;
                po_X = _S_left(po_X);
            }
        }
        catch (...)
        {
            _Erase(po_Top);
            throw;
        }
        return po_Top;
    }
    ~stree() { clear(); }
    iterator begin(void) { return (Node *)_HeadLink->m_poLeft; }
    iterator end(void) { return _HeadLink; }
    const_iterator begin(void) const { return (Node *)_HeadLink->m_poLeft; }
    const_iterator end(void) const { return _HeadLink; }
    iterator lower_bound(const K &ro_Key)
    {
        Node *po_Up = _HeadLink;
        Node *po_Node = _M_root();
        while (po_Node != 0)
            if (!key_compare(_S_key(po_Node), ro_Key))
                po_Up = po_Node, po_Node = _S_left(po_Node);
            else
                po_Node = _S_right(po_Node);
        return iterator(po_Up);
    }
    static const K &_S_key(sTreeLink *po_Link) { return KFN::_Get(((Node *)po_Link)->m_oValue); }
    iterator find(const K &ro_Key)
    {
        Node *po_Up = _HeadLink;
        Node *po_Node = (Node *)_HeadLink->m_poParent;
        while (po_Node != 0)
            if (!key_compare(KFN::_Get(po_Node->m_oValue), ro_Key))
                po_Up = po_Node, po_Node = (Node *)po_Node->m_poLeft;
            else
                po_Node = (Node *)po_Node->m_poRight;
        iterator o_It = iterator(po_Up);
        return (o_It == end() || key_compare(ro_Key, _S_key(o_It._Ptr))) ? end() : o_It;
    }
    const_iterator find(const K &ro_Key) const
    {
        Node *po_Up = _HeadLink;
        Node *po_Node = (Node *)_HeadLink->m_poParent;
        while (po_Node != 0)
            if (!key_compare(KFN::_Get(po_Node->m_oValue), ro_Key))
                po_Up = po_Node, po_Node = (Node *)po_Node->m_poLeft;
            else
                po_Node = (Node *)po_Node->m_poRight;
        const_iterator o_It = const_iterator(po_Up);
        return (o_It == end() || key_compare(ro_Key, _S_key(o_It._Ptr))) ? end() : o_It;
    }
    iterator upper_bound(const K &ro_Key)
    {
        Node *po_Up = _HeadLink;
        Node *po_Node = _M_root();
        while (po_Node != 0)
            if (key_compare(ro_Key, _S_key(po_Node)))
                po_Up = po_Node, po_Node = _S_left(po_Node);
            else
                po_Node = _S_right(po_Node);
        return iterator(po_Up);
    }
    spair<iterator, iterator> equal_range(const K &ro_Key) { return spair<iterator, iterator>(lower_bound(ro_Key), upper_bound(ro_Key)); }
    unsigned int erase(const K &ro_Key)
    {
        spair<iterator, iterator> o_Range = equal_range(ro_Key);
        unsigned int uiCount = 0;
        _Distance(o_Range.first, o_Range.second, uiCount);
        erase(o_Range.first, o_Range.second);
        return uiCount;
    }
    void erase(iterator o_First, iterator o_Last)
    {
        if (o_First == begin() && o_Last == end())
            clear();
        else
            while (o_First != o_Last)
                erase(o_First++);
    }
    void erase(iterator o_It)
    {
        _M_destroy_node((Node *)_Rb_tree_rebalance_for_erase(o_It._Ptr, _HeadLink->m_poParent, _HeadLink->m_poLeft, _HeadLink->m_poRight));
        --_Size;
    }
    void _M_destroy_node(Node *po_Node)
    {
        sallocator<V>::destroy(&po_Node->m_oValue);
        _M_put_node(po_Node);
    }
    Node *_M_create_node(const V &ro_Value)
    {
        Node *po_Node = _M_get_node();
        try
        {
            construct(&po_Node->m_oValue, ro_Value);
        }
        catch (...)
        {
            _M_put_node(po_Node);
            throw;
        }
        return po_Node;
    }
    static Node *&_S_left(sTreeLink *po_Node) { return (Node *&)po_Node->m_poLeft; }
    static Node *&_S_right(sTreeLink *po_Node) { return (Node *&)po_Node->m_poRight; }
    static Node *&_S_parent(sTreeLink *po_Node) { return (Node *&)po_Node->m_poParent; }
    static unsigned char &_S_color(sTreeLink *po_Node) { return po_Node->m_eColor; }
    static Node *_S_minimum(sTreeLink *po_Node) { return (Node *)usnd::_S_minimum(po_Node); }
    static Node *_S_maximum(sTreeLink *po_Node) { return (Node *)usnd::_S_maximum(po_Node); }
    static V &_S_value(sTreeLink *po_Node) { return ((Node *)po_Node)->m_oValue; }
    iterator _Insert(sTreeLink *po_X_, sTreeLink *po_Y, const V &ro_Value)
    {
        Node *po_X = (Node *)po_X_;
        Node *po_New;

        if (po_Y == _HeadLink || po_X != 0 || key_compare(KFN::_Get(ro_Value), _S_key(po_Y)))
        {
            po_New = _M_create_node(ro_Value);
            _S_left(po_Y) = po_New;
            if (po_Y == _HeadLink)
            {
                _M_root() = po_New;
                _M_rightmost() = po_New;
            }
            else if (po_Y == _M_leftmost())
                _M_leftmost() = po_New;
        }
        else
        {
            po_New = _M_create_node(ro_Value);
            _S_right(po_Y) = po_New;
            if (po_Y == _M_rightmost())
                _M_rightmost() = po_New;
        }
        _S_parent(po_New) = (Node *)po_Y;
        _S_left(po_New) = 0;
        _S_right(po_New) = 0;
        _Rb_tree_rebalance(po_New, _HeadLink->m_poParent);
        ++_Size;
        return iterator(po_New);
    }

    iterator insert_equal(const V &ro_Value)
    {
        Node *po_Up = _HeadLink;
        Node *po_Node = _M_root();

        while (po_Node != 0)
        {
            po_Up = po_Node;
            po_Node = key_compare(KFN::_Get(ro_Value), _S_key(po_Node)) ? _S_left(po_Node) : _S_right(po_Node);
        }
        return _Insert(po_Node, po_Up, ro_Value);
    }

    iterator insert_equal(iterator o_It, const V &ro_Value)
    {
        sTreeLink *po_Pos = o_It._Ptr;

        if (po_Pos == _HeadLink->m_poLeft)
        {
            if (size() > 0 && !key_compare(_S_key(po_Pos), KFN::_Get(ro_Value)))
                return _Insert(po_Pos, po_Pos, ro_Value);
            else
                return insert_equal(ro_Value);
        }
        else if (po_Pos == _HeadLink)
        {
            if (!key_compare(KFN::_Get(ro_Value), _S_key(_M_rightmost())))
                return _Insert(0, _M_rightmost(), ro_Value);
            else
                return insert_equal(ro_Value);
        }
        else
        {
            iterator o_Before = o_It;

            --o_Before;
            if (!key_compare(KFN::_Get(ro_Value), _S_key(o_Before._Ptr)) && !key_compare(_S_key(po_Pos), KFN::_Get(ro_Value)))
            {
                if (_S_right(o_Before._Ptr) == 0)
                    return _Insert(0, o_Before._Ptr, ro_Value);
                else
                    return _Insert(po_Pos, po_Pos, ro_Value);
            }
            else
                return insert_equal(ro_Value);
        }
    }
    spair<iterator, bool> insert(const V &ro_Value)
    {
        Node *po_Up = _HeadLink;
        Node *po_Node = _M_root();
        bool bLess = true;

        while (po_Node != 0)
        {
            po_Up = po_Node;
            bLess = key_compare(KFN::_Get(ro_Value), _S_key(po_Node));
            po_Node = bLess ? _S_left(po_Node) : _S_right(po_Node);
        }
        iterator o_It = iterator(po_Up);
        if (bLess)
            if (o_It == begin())
                return spair<iterator, bool>(_Insert(po_Node, po_Up, ro_Value), true);
            else
                --o_It;
        if (key_compare(_S_key(o_It._Ptr), KFN::_Get(ro_Value)))
            return spair<iterator, bool>(_Insert(po_Node, po_Up, ro_Value), true);
        return spair<iterator, bool>(o_It, false);
    }
    iterator insert(iterator o_It, const V &ro_Value)
    {
        if (o_It._Ptr == _HeadLink->m_poLeft)
        {
            if (size() > 0 && key_compare(KFN::_Get(ro_Value), _S_key(o_It._Ptr)))
                return _Insert(o_It._Ptr, o_It._Ptr, ro_Value);
            else
                return insert(ro_Value).first;
        }
        else if (o_It._Ptr == _HeadLink)
        {
            if (key_compare(_S_key(_M_rightmost()), KFN::_Get(ro_Value)))
                return _Insert(0, _M_rightmost(), ro_Value);
            else
                return insert(ro_Value).first;
        }
        else
        {
            iterator o_Before = o_It;

            --o_Before;
            if (key_compare(_S_key(o_Before._Ptr), KFN::_Get(ro_Value)) && key_compare(KFN::_Get(ro_Value), _S_key(o_It._Ptr)))
            {
                if (_S_right(o_Before._Ptr) == 0)
                    return _Insert(0, o_Before._Ptr, ro_Value);
                else
                    return _Insert(o_It._Ptr, o_It._Ptr, ro_Value);
            }
            else
                return insert(ro_Value).first;
        }
    }
    void _Erase(Node *po_Node)
    {
        while (po_Node != 0)
        {
            _Erase(_S_right(po_Node));
            Node *po_Left = _S_left(po_Node);
            _M_destroy_node(po_Node);
            po_Node = po_Left;
        }
    }
    void clear(void)
    {
        if (_Size != 0)
        {
            _Erase(_M_root());
            _M_leftmost() = _HeadLink;
            _M_root() = 0;
            _M_rightmost() = _HeadLink;
            _Size = 0;
        }
    }
    unsigned int size(void) const { return _Size; }
    unsigned int _Size;
    CMP          key_compare;
};

template <class K, class T, class CMP> struct map
{
    typedef spair<const K, T> V;
    struct _Kfn
    {
        static const K &_Get(const V &ro_Value) { return ro_Value.first; }
    };
    typedef stree<K, V, _Kfn, CMP> _Imp;
    typedef typename _Imp::iterator iterator;
    map(void) : _Tr(CMP(), sallocator<V>()) {}
    map(const map<K, T, CMP> &ro_Map) : _Tr(ro_Map._Tr) {}
    explicit map(const CMP &ro_Pred, const sallocator<V> &ro_Alloc = sallocator<V>()) : _Tr(ro_Pred, ro_Alloc) {}
    iterator begin(void) { return _Tr.begin(); }
    iterator end(void) { return _Tr.end(); }
    unsigned int size(void) const { return _Tr.size(); }
    void clear(void) { _Tr.clear(); }
    iterator find(const K &ro_Key) { return _Tr.find(ro_Key); }
    iterator lower_bound(const K &ro_Key) { return _Tr.lower_bound(ro_Key); }
    T &operator[](const K &ro_Key)
    {
        iterator o_It = lower_bound(ro_Key);

        if (o_It == end() || CMP()(ro_Key, (*o_It).first))
            o_It = insert(o_It, V(ro_Key, T()));
        return (*o_It).second;
    }
    iterator insert(iterator o_It, const V &ro_Value) { return _Tr.insert(o_It, ro_Value); }
    void erase(iterator o_It) { _Tr.erase(o_It); }
    unsigned int erase(const K &ro_Key) { return _Tr.erase(ro_Key); }
    spair<iterator, bool> insert(const V &ro_Value) { return _Tr.insert(ro_Value); }
    _Imp _Tr;
};

template <class K, class T, class CMP> struct multimap
{
    typedef spair<const K, T> V;
    struct _Kfn
    {
        static const K &_Get(const V &ro_Value) { return ro_Value.first; }
    };
    typedef stree<K, V, _Kfn, CMP> _Imp;
    typedef typename _Imp::iterator iterator;
    multimap(void) : _Tr(CMP(), sallocator<V>()) {}
    multimap(const multimap<K, T, CMP> &ro_Map) : _Tr(ro_Map._Tr) {}
    explicit multimap(const CMP &ro_Pred, const sallocator<V> &ro_Alloc = sallocator<V>()) : _Tr(ro_Pred, ro_Alloc) {}
    iterator begin(void) { return _Tr.begin(); }
    iterator end(void) { return _Tr.end(); }
    unsigned int size(void) const { return _Tr.size(); }
    void clear(void) { _Tr.clear(); }
    iterator upper_bound(const K &ro_Key) { return _Tr.upper_bound(ro_Key); }
    iterator insert(const V &ro_Value) { return _Tr.insert_equal(ro_Value); }
    iterator insert(iterator o_It, const V &ro_Value) { return _Tr.insert_equal(o_It, ro_Value); }
    _Imp _Tr;
};

template <class K, class CMP> struct set
{
    struct _Kfn
    {
        static const K &_Get(const K &ro_Value) { return ro_Value; }
    };
    typedef stree<K, K, _Kfn, CMP> _Imp;
    typedef typename _Imp::const_iterator iterator;
    set(void) : _Tr(CMP(), sallocator<K>()) {}
    set(const set<K, CMP> &ro_Set) : _Tr(ro_Set._Tr) {}
    explicit set(const CMP &ro_Pred, const sallocator<K> &ro_Alloc = sallocator<K>()) : _Tr(ro_Pred, ro_Alloc) {}
    iterator begin(void) const { return _Tr.begin(); }
    iterator end(void) const { return _Tr.end(); }
    unsigned int size(void) const { return _Tr.size(); }
    spair<iterator, bool> insert(const K &ro_Value)
    {
        spair<_Imp::iterator, bool> o_Pair = _Tr.insert(ro_Value);

        return spair<iterator, bool>(o_Pair.first, o_Pair.second);
    }
    unsigned int erase(const K &ro_Key) { return _Tr.erase(ro_Key); }
    iterator find(const K &ro_Key) const { return _Tr.find(ro_Key); }
    void clear(void) { _Tr.clear(); }
    _Imp _Tr;
};

template <class K, class T, class CMP> struct smap : public map<K, T, CMP>
{
    typedef typename map<K, T, CMP>::V V;
    smap(void) {}
    explicit smap(const CMP &ro_Pred) : map<K, T, CMP>(ro_Pred) {}
    smap(const smap<K, T, CMP> &ro_Map) : map<K, T, CMP>(ro_Map) {}
};

template <class K, class T, class CMP> struct smap_class : public smap<K, T, CMP>
{
    typedef typename map<K, T, CMP>::V V;
    explicit smap_class(const CMP &ro_Pred = CMP()) : smap<K, T, CMP>(ro_Pred) {}
    smap_class(const smap_class<K, T, CMP> &ro_Map) : smap<K, T, CMP>(ro_Map) {}
};

template <class K, class T, class CMP> struct smultimap : public multimap<K, T, CMP>
{
    typedef typename multimap<K, T, CMP>::V V;
    smultimap(void) {}
    explicit smultimap(const CMP &ro_Pred) : multimap<K, T, CMP>(ro_Pred) {}
    smultimap(const smultimap<K, T, CMP> &ro_Map) : multimap<K, T, CMP>(ro_Map) {}
};

template <class K, class T, class CMP> struct smultimap_class : public smultimap<K, T, CMP>
{
    typedef typename multimap<K, T, CMP>::V V;
    smultimap_class(void) {}
    smultimap_class(const smultimap_class<K, T, CMP> &ro_Map) : smultimap<K, T, CMP>(ro_Map) {}
};

template <class K, class CMP> struct sset : public set<K, CMP>
{
    sset(void) {}
    explicit sset(const CMP &ro_Pred) : set<K, CMP>(ro_Pred) {}
    sset(const sset<K, CMP> &ro_Map) : set<K, CMP>(ro_Map) {}
};

template <class K, class CMP> struct sset_class : public sset<K, CMP>
{
    sset_class(void) {}
    sset_class(const sset_class<K, CMP> &ro_Map) : sset<K, CMP>(ro_Map) {}
};

}

#endif
