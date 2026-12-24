#ifndef NET_NETMAP_HPP
#define NET_NETMAP_HPP

#include "NET/netstl.hpp"

namespace _STL
{
template <class _T1, class _T2> struct pair
{
    _T1 first;
    _T2 second;
    pair(void) : first(_T1()), second(_T2()) {}
    pair(const _T1 &__a, const _T2 &__b) : first(__a), second(__b) {}
    template <class _U1, class _U2> pair(const pair<_U1, _U2> &__p) : first(__p.first), second(__p.second) {}
    pair(const pair<_T1, _T2> &__o) : first(__o.first), second(__o.second) {}
};

template <class _Tp> struct less
{
    bool operator()(const _Tp &__x, const _Tp &__y) const { return __x < __y; }
};

template <class _Pair, class _Key> struct _Select1st_hint
{
    const _Key &operator()(const _Pair &__x) const { return __x.first; }
};

template <class _Tp> class auto_ptr
{
public:
    explicit auto_ptr(_Tp *__px = 0) : _M_p(__px) {}
    ~auto_ptr() { delete _M_p; }
    _Tp *get(void) const { return _M_p; }
    _Tp *operator->(void) const { return _M_p; }
    _Tp *release(void)
    {
        _Tp *__px = _M_p;

        _M_p = 0;
        return __px;
    }

private:
    _Tp *_M_p;
};

struct bidirectional_iterator_tag
{
};

template <class _BidirectionalIterator, class _Distance>
inline void __distance(_BidirectionalIterator __first, _BidirectionalIterator __last, _Distance &__n, bidirectional_iterator_tag)
{
    while (__first != __last)
    {
        ++__first;
        ++__n;
    }
}

template <class _BidirectionalIterator> inline ptrdiff_t __distance(const _BidirectionalIterator &__first, const _BidirectionalIterator &__last, bidirectional_iterator_tag)
{
    _BidirectionalIterator __it(__first);
    ptrdiff_t              __n = 0;

    while (__it != __last)
    {
        ++__it;
        ++__n;
    }
    return __n;
}
template <class _InputIterator> inline ptrdiff_t distance(const _InputIterator &__first, const _InputIterator &__last)
{
    return __distance(__first, __last, bidirectional_iterator_tag());
}
template <class _InputIterator, class _Distance> inline void distance(_InputIterator __first, _InputIterator __last, _Distance &__n)
{
    __distance(__first, __last, __n, bidirectional_iterator_tag());
}

template <class _InputIter, class _Function> inline _Function for_each(_InputIter __first, _InputIter __last, _Function __f)
{
    for (; __first != __last; ++__first)
        __f(*__first);
    return __f;
}

struct _Rb_tree_node_base
{
    typedef _Rb_tree_node_base *_Base_ptr;
    bool      _M_color;
    _Base_ptr _M_parent;
    _Base_ptr _M_left;
    _Base_ptr _M_right;
};

template <class _Value> struct _Rb_tree_node : public _Rb_tree_node_base
{
    _Value _M_value_field;
};

struct _Rb_tree_base_iterator;

template <class _Dummy> class _Rb_global
{
public:
    __declspec(dllimport) static void __cdecl _Rebalance(_Rb_tree_node_base *__x, _Rb_tree_node_base *&__root);
    __declspec(dllimport) static _Rb_tree_node_base *__cdecl _Rebalance_for_erase(_Rb_tree_node_base *__z, _Rb_tree_node_base *&__root, _Rb_tree_node_base *&__leftmost,
                                                           _Rb_tree_node_base *&__rightmost);
    __declspec(dllimport) static void __cdecl _M_increment(_Rb_tree_base_iterator *);
    __declspec(dllimport) static void __cdecl _M_decrement(_Rb_tree_base_iterator *);
};
typedef _Rb_global<bool> _Rb_global_inst;

struct _Rb_tree_base_iterator
{
    typedef _Rb_tree_node_base::_Base_ptr _Base_ptr;
    _Base_ptr _M_node;
    bool operator==(const _Rb_tree_base_iterator &__y) const { return _M_node == __y._M_node; }
    bool operator!=(const _Rb_tree_base_iterator &__y) const { return _M_node != __y._M_node; }
};

template <class _Value> struct _Rb_tree_iterator : public _Rb_tree_base_iterator
{
    typedef _Rb_tree_iterator<_Value> _Self;
    typedef _Rb_tree_node<_Value>    *_Link_type;
    _Rb_tree_iterator(void) { _M_node = 0; }
    _Rb_tree_iterator(_Link_type __x) { _M_node = __x; }
    _Rb_tree_iterator(const _Rb_tree_iterator<_Value> &__it) { _M_node = __it._M_node; }
    _Value &operator*(void) const { return _Link_type(_M_node)->_M_value_field; }
    _Value *operator->(void) const { return &(operator*()); }
    _Self &operator++(void)
    {
        _Rb_global_inst::_M_increment(this);
        return *this;
    }
    _Self operator++(int)
    {
        _Self __tmp = *this;
        _Rb_global_inst::_M_increment(this);
        return __tmp;
    }
    _Self &operator--(void)
    {
        _Rb_global_inst::_M_decrement(this);
        return *this;
    }
};

template <class _Tp1, class _Tp2> inline const allocator<_Tp2> &__stl_alloc_rebind(const allocator<_Tp1> &__a, const _Tp2 *) { return (const allocator<_Tp2> &)(__a); }

template <class _Tp> struct _Rb_tree_base
{
    typedef _Rb_tree_node<_Tp> _Node;
    typedef allocator<_Tp>     allocator_type;
    _Rb_tree_base(const allocator_type &__a) : _M_header(__stl_alloc_rebind(__a, (_Node *)0), (_Node *)0) { _M_header._M_data = _M_header.allocate(1); }
    ~_Rb_tree_base() { _M_header.deallocate(_M_header._M_data, 1); }
    _STLP_alloc_proxy<_Node *, _Node> _M_header;
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare> class _Rb_tree : public _Rb_tree_base<_Value>
{
public:
    typedef _Rb_tree_node_base            *_Base_ptr;
    typedef _Rb_tree_node<_Value>         *_Link_type;
    typedef _Rb_tree_iterator<_Value>      iterator;
    typedef size_t                         size_type;
    typedef _Key                           key_type;
    typedef _Value                         value_type;

protected:
    size_type _M_node_count;
    _Compare  _M_key_compare;

    _Link_type _M_create_node(const value_type &__x)
    {
        _Link_type __tmp = _M_header.allocate(1);
        try
        {
            _Construct(&__tmp->_M_value_field, __x);
        }
        catch (...)
        {
            _M_header.deallocate(__tmp, 1);
            throw;
        }
        return __tmp;
    }
    _Link_type &_M_root(void) const { return (_Link_type &)_M_header._M_data->_M_parent; }
    _Link_type &_M_leftmost(void) const { return (_Link_type &)_M_header._M_data->_M_left; }
    _Link_type &_M_rightmost(void) const { return (_Link_type &)_M_header._M_data->_M_right; }
    static _Link_type &_S_left(_Link_type __x) { return (_Link_type &)(__x->_M_left); }
    static _Link_type &_S_right(_Link_type __x) { return (_Link_type &)(__x->_M_right); }
    static _Link_type &_S_parent(_Link_type __x) { return (_Link_type &)(__x->_M_parent); }
    static value_type &_S_value(_Link_type __x) { return __x->_M_value_field; }
    static const _Key &_S_key(_Link_type __x) { return _KeyOfValue()(_S_value(__x)); }
    static bool &_S_color(_Link_type __x) { return (bool &)(__x->_M_color); }
    static _Link_type &_S_left(_Base_ptr __x) { return (_Link_type &)(__x->_M_left); }
    static _Link_type &_S_right(_Base_ptr __x) { return (_Link_type &)(__x->_M_right); }
    static const _Key &_S_key(_Base_ptr __x) { return _KeyOfValue()(_S_value(_Link_type(__x))); }

private:
    iterator _M_insert(_Base_ptr __x, _Base_ptr __y, const value_type &__v, _Base_ptr __w = 0);
    void     _M_erase(_Link_type __x);
    void     _M_empty_initialize(void)
    {
        _S_color(_M_header._M_data) = false;
        _M_root() = 0;
        _M_leftmost() = _M_header._M_data;
        _M_rightmost() = _M_header._M_data;
    }

public:
    _Rb_tree(const _Compare &__comp, const allocator<_Value> &__a) : _Rb_tree_base<_Value>(__a), _M_node_count(0), _M_key_compare(__comp) { _M_empty_initialize(); }
    ~_Rb_tree() { clear(); }
    _Compare  key_comp(void) const { return _M_key_compare; }
    iterator  begin(void) { return iterator(_M_leftmost()); }
    iterator  end(void) { return iterator(_M_header._M_data); }
    size_type size(void) const { return _M_node_count; }

    pair<iterator, bool> insert_unique(const value_type &__x);
    iterator             insert_unique(iterator __position, const value_type &__x);

    void erase(iterator __position)
    {
        _Link_type __y = (_Link_type)_Rb_global_inst::_Rebalance_for_erase(__position._M_node, _M_header._M_data->_M_parent, _M_header._M_data->_M_left,
                                                                           _M_header._M_data->_M_right);
        _Destroy(&__y->_M_value_field);
        _M_header.deallocate(__y, 1);
        --_M_node_count;
    }
    size_type erase(const key_type &__x)
    {
        pair<iterator, iterator> __p = equal_range(__x);
        size_type                __n = 0;
        distance(__p.first, __p.second, __n);
        erase(__p.first, __p.second);
        return __n;
    }
    void erase(iterator __first, iterator __last)
    {
        if (__first == begin() && __last == end())
            clear();
        else
            while (__first != __last)
                erase(__first++);
    }
    void clear(void)
    {
        if (_M_node_count != 0)
        {
            _M_erase(_M_root());
            _M_leftmost() = _M_header._M_data;
            _M_root() = 0;
            _M_rightmost() = _M_header._M_data;
            _M_node_count = 0;
        }
    }

    template <class _KT> iterator find(const _KT &__x) { return iterator(_M_find(__x)); }
    template <class _KT> _Rb_tree_node<_Value> *_M_find(const _KT &__k) const
    {
        _Link_type __y = _M_header._M_data;
        _Link_type __x = _M_root();

        while (__x != 0)
            if (!_M_key_compare(_S_key(__x), __k))
                __y = __x, __x = _S_left(__x);
            else
                __x = _S_right(__x);
        if (__y == _M_header._M_data || _M_key_compare(__k, _S_key(__y)))
            __y = _M_header._M_data;
        return __y;
    }
    _Link_type _M_lower_bound(const key_type &__k) const
    {
        _Link_type __y = _M_header._M_data;
        _Link_type __x = _M_root();

        while (__x != 0)
            if (!_M_key_compare(_S_key(__x), __k))
                __y = __x, __x = _S_left(__x);
            else
                __x = _S_right(__x);
        return __y;
    }
    _Link_type _M_upper_bound(const key_type &__k) const
    {
        _Link_type __y = _M_header._M_data;
        _Link_type __x = _M_root();

        while (__x != 0)
            if (_M_key_compare(__k, _S_key(__x)))
                __y = __x, __x = _S_left(__x);
            else
                __x = _S_right(__x);
        return __y;
    }
    iterator lower_bound(const key_type &__x) { return iterator(_M_lower_bound(__x)); }
    iterator upper_bound(const key_type &__x) { return iterator(_M_upper_bound(__x)); }
    pair<iterator, iterator> equal_range(const key_type &__x) { return pair<iterator, iterator>(lower_bound(__x), upper_bound(__x)); }
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare>
_Rb_tree_iterator<_Value> _Rb_tree<_Key, _Value, _KeyOfValue, _Compare>::_M_insert(_Rb_tree_node_base *__x_, _Rb_tree_node_base *__y_, const _Value &__v,
                                                                                    _Rb_tree_node_base *__w_)
{
    _Link_type __w = (_Link_type)__w_;
    _Link_type __x = (_Link_type)__x_;
    _Link_type __y = (_Link_type)__y_;
    _Link_type __z;

    if (__y == _M_header._M_data || (__w == 0 && (__x != 0 || _M_key_compare(_KeyOfValue()(__v), _S_key(__y)))))
    {
        __z = _M_create_node(__v);
        _S_left(__y) = __z;
        if (__y == _M_header._M_data)
        {
            _M_root() = __z;
            _M_rightmost() = __z;
        }
        else if (__y == _M_leftmost())
            _M_leftmost() = __z;
    }
    else
    {
        __z = _M_create_node(__v);
        _S_right(__y) = __z;
        if (__y == _M_rightmost())
            _M_rightmost() = __z;
    }
    _S_parent(__z) = __y;
    _S_left(__z) = 0;
    _S_right(__z) = 0;
    _Rb_global_inst::_Rebalance(__z, _M_header._M_data->_M_parent);
    ++_M_node_count;
    return iterator(__z);
}

template <class _Key, class _Value, class _KeyOfValue, class _Compare>
pair<_Rb_tree_iterator<_Value>, bool> _Rb_tree<_Key, _Value, _KeyOfValue, _Compare>::insert_unique(const _Value &__v)
{
    _Link_type __y = _M_header._M_data;
    _Link_type __x = _M_root();
    bool       __comp = true;

    while (__x != 0)
    {
        __y = __x;
        __comp = _M_key_compare(_KeyOfValue()(__v), _S_key(__x));
        __x = __comp ? _S_left(__x) : _S_right(__x);
    }
    iterator __j = iterator(__y);
    if (__comp)
        if (__j == begin())
            return pair<iterator, bool>(_M_insert(__x, __y, __v), true);
        else
            --__j;
    if (_M_key_compare(_S_key(__j._M_node), _KeyOfValue()(__v)))
        return pair<iterator, bool>(_M_insert(__x, __y, __v), true);
    return pair<iterator, bool>(__j, false);
}

template <class _Key, class _Value, class _KeyOfValue, class _Compare>
_Rb_tree_iterator<_Value> _Rb_tree<_Key, _Value, _KeyOfValue, _Compare>::insert_unique(_Rb_tree_iterator<_Value> __position, const _Value &__v)
{
    if (__position._M_node == _M_header._M_data->_M_left)
    {
        if (size() <= 0)
            return insert_unique(__v).first;

        if (_M_key_compare(_KeyOfValue()(__v), _S_key(__position._M_node)))
            return _M_insert(__position._M_node, __position._M_node, __v);
        else
        {
            iterator __after = __position;
            ++__after;

            if (__after._M_node == _M_header._M_data)
                return _M_insert(0, __position._M_node, __v, __position._M_node);

            bool __comp_pos_v = _M_key_compare(_S_key(__position._M_node), _KeyOfValue()(__v));

            if (__comp_pos_v && _M_key_compare(_KeyOfValue()(__v), _S_key(__after._M_node)))
            {
                if (_S_right(__position._M_node) == 0)
                    return _M_insert(0, __position._M_node, __v, __position._M_node);
                else
                    return _M_insert(__after._M_node, __after._M_node, __v);
            }
            else
            {
                if (__comp_pos_v == false)
                    return __position;
                else
                    return insert_unique(__v).first;
            }
        }
    }
    else if (__position._M_node == _M_header._M_data)
    {
        if (_M_key_compare(_S_key(_M_rightmost()), _KeyOfValue()(__v)))
            return _M_insert(0, _M_rightmost(), __v, __position._M_node);
        else
            return insert_unique(__v).first;
    }
    else
    {
        iterator __before = __position;
        --__before;

        bool __comp_v_pos = _M_key_compare(_KeyOfValue()(__v), _S_key(__position._M_node));

        if (__comp_v_pos && _M_key_compare(_S_key(__before._M_node), _KeyOfValue()(__v)))
        {
            if (_S_right(__before._M_node) == 0)
                return _M_insert(0, __before._M_node, __v, __before._M_node);
            else
                return _M_insert(__position._M_node, __position._M_node, __v);
        }
        else
        {
            iterator __after = __position;
            ++__after;

            bool __comp_pos_v = !__comp_v_pos;
            if (!__comp_v_pos)
                __comp_pos_v = _M_key_compare(_S_key(__position._M_node), _KeyOfValue()(__v));

            if ((!__comp_v_pos) && __comp_pos_v && (__after._M_node == _M_header._M_data || _M_key_compare(_KeyOfValue()(__v), _S_key(__after._M_node))))
            {
                if (_S_right(__position._M_node) == 0)
                    return _M_insert(0, __position._M_node, __v, __position._M_node);
                else
                    return _M_insert(__after._M_node, __after._M_node, __v);
            }
            else
            {
                if (__comp_v_pos == __comp_pos_v)
                    return __position;
                else
                    return insert_unique(__v).first;
            }
        }
    }
}

template <class _Key, class _Value, class _KeyOfValue, class _Compare> void _Rb_tree<_Key, _Value, _KeyOfValue, _Compare>::_M_erase(_Link_type __x)
{
    while (__x != 0)
    {
        _M_erase(_S_right(__x));
        _Link_type __y = _S_left(__x);
        _Destroy(&__x->_M_value_field);
        _M_header.deallocate(__x, 1);
        __x = __y;
    }
}

template <class _Key, class _Tp, class _Compare = less<_Key> > class map
{
public:
    typedef _Key                  key_type;
    typedef pair<const _Key, _Tp> value_type;

private:
    typedef _Rb_tree<key_type, value_type, _Select1st_hint<value_type, _Key>, _Compare> _Rep_type;
    _Rep_type _M_t;

public:
    typedef typename _Rep_type::iterator  iterator;
    typedef typename _Rep_type::size_type size_type;
    map(void) : _M_t(_Compare(), allocator<value_type>()) {}
    _Compare  key_comp(void) const { return _M_t.key_comp(); }
    iterator  begin(void) { return _M_t.begin(); }
    iterator  end(void) { return _M_t.end(); }
    size_type size(void) const { return _M_t.size(); }
    _Tp &operator[](const key_type &__k)
    {
        iterator __i = lower_bound(__k);
        if (__i == end() || key_comp()(__k, (*__i).first))
            __i = insert(__i, value_type(__k, _Tp()));
        return (*__i).second;
    }
    pair<iterator, bool> insert(const value_type &__x) { return _M_t.insert_unique(__x); }
    iterator             insert(iterator position, const value_type &__x) { return _M_t.insert_unique(position, __x); }
    void                 erase(iterator __position) { _M_t.erase(__position); }
    size_type            erase(const key_type &__x) { return _M_t.erase(__x); }
    void                 clear(void) { _M_t.clear(); }
    iterator             find(const key_type &__x) { return _M_t.find(__x); }
    iterator             lower_bound(const key_type &__x) { return _M_t.lower_bound(__x); }
};
}

#endif
