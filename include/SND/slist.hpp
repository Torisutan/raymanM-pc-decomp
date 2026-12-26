#ifndef SND_SLIST_HPP
#define SND_SLIST_HPP

#include "SND/smap.hpp"

namespace usnd
{
struct sListLink
{
    sListLink *m_poNext;
    sListLink *m_poPrev;
};

template <class T> struct sListNode : public sListLink
{
    T m_oValue;
};

template <class T> struct slist_base
{
    typedef sListNode<T> Node;
    slist_base(void)
    {
        _Head = sallocator<Node>::allocate(1);
        _Head->m_poNext = _Head;
        _Head->m_poPrev = _Head;
    }
    slist_base(const sallocator<T> &)
    {
        try
        {
            _Head = _M_get_node();
            _Head->m_poNext = _Head;
            _Head->m_poPrev = _Head;
        }
        catch (...)
        {
            throw;
        }
    }
    ~slist_base() { clear(); _M_put_node(_Head); }
    void clear(void)
    {
        Node *po_Node = (Node *)_Head->m_poNext;
        while (po_Node != _Head)
        {
            Node *po_Old = po_Node;
            po_Node = (Node *)po_Node->m_poNext;
            sallocator<T>::destroy(&po_Old->m_oValue);
            _M_put_node(po_Old);
        }
        _Head->m_poNext = _Head;
        _Head->m_poPrev = _Head;
    }
    Node *_M_get_node(void) { return sallocator<Node>::allocate(1); }
    void _M_put_node(Node *po_Node) { sallocator<Node>::deallocate(po_Node, 1); }
    Node *_Head;
};

struct sbidirectional_tag {};
template <class I> inline void __sdistance(I o_First, I o_Last, size_t &ro_Count, sbidirectional_tag)
{
    while (o_First != o_Last)
    {
        ++o_First;
        ++ro_Count;
    }
}
template <class I> inline void sdistance(I o_First, I o_Last, size_t &ro_Count) { __sdistance(o_First, o_Last, ro_Count, sbidirectional_tag()); }

template <class T> struct slist : public slist_base<T>
{
    typedef sListNode<T> Node;
    struct iterator
    {
        iterator(void) {}
        iterator(Node *po_Node) : _Ptr(po_Node) {}
        iterator(const iterator &ro_It) : _Ptr(ro_It._Ptr) {}
        T &operator*(void) const { return (*_Ptr).m_oValue; }
        iterator &operator++(void) { _Ptr = (Node *)(_Ptr->m_poNext); return *this; }
        iterator operator++(int) { iterator o_Old = *this; ++*this; return o_Old; }
        bool operator==(const iterator &ro_It) const { return _Ptr == ro_It._Ptr; }
        bool operator!=(const iterator &ro_It) const { return _Ptr != ro_It._Ptr; }
        Node *_Ptr;
    };
    struct const_iterator
    {
        const_iterator(void) {}
        const_iterator(Node *po_Node) : _Ptr(po_Node) {}
        const_iterator(const iterator &ro_It) : _Ptr(ro_It._Ptr) {}
        const T &operator*(void) const { return (*_Ptr).m_oValue; }
        const_iterator &operator++(void) { _Ptr = (Node *)(_Ptr->m_poNext); return *this; }
        bool operator==(const const_iterator &ro_It) const { return _Ptr == ro_It._Ptr; }
        bool operator!=(const const_iterator &ro_It) const { return _Ptr != ro_It._Ptr; }
        Node *_Ptr;
    };
    slist(void) : slist_base<T>(sallocator<T>()) {}

    slist(int) {}
    iterator begin(void) { return (Node *)_Head->m_poNext; }
    iterator end(void) { return _Head; }
    const_iterator begin(void) const { return (Node *)_Head->m_poNext; }
    const_iterator end(void) const { return _Head; }
    size_t size(void) const
    {
        size_t uiCount = 0;

        sdistance(begin(), end(), uiCount);
        return uiCount;
    }
    T &front(void) { return *begin(); }
    bool empty(void) const { return _Head->m_poNext == _Head; }
    Node *_M_create_node(const T &ro_Value)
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
    iterator insert(iterator o_It, const T &ro_Value)
    {
        Node *po_New = _M_create_node(ro_Value);
        po_New->m_poNext = o_It._Ptr;
        po_New->m_poPrev = o_It._Ptr->m_poPrev;
        ((Node *)(o_It._Ptr->m_poPrev))->m_poNext = po_New;
        o_It._Ptr->m_poPrev = po_New;
        return po_New;
    }
    iterator erase(iterator o_It)
    {
        Node *po_Next = (Node *)(o_It._Ptr->m_poNext);
        Node *po_Prev = (Node *)(o_It._Ptr->m_poPrev);

        po_Prev->m_poNext = po_Next;
        po_Next->m_poPrev = po_Prev;
        sallocator<T>::destroy(&((Node *)o_It._Ptr)->m_oValue);
        _M_put_node((Node *)o_It._Ptr);
        return iterator(po_Next);
    }
    void push_back(const T &ro_Value) { insert(end(), ro_Value); }
    void remove(const T &ro_Value)
    {
        iterator o_First = begin();
        iterator o_Last = end();

        while (o_First != o_Last)
        {
            iterator o_Next = o_First;
            ++o_Next;
            if (*o_First == ro_Value)
                erase(o_First);
            o_First = o_Next;
        }
    }
    void pop_front(void) { erase(begin()); }
    void push_front(const T &ro_Value) { insert(begin(), ro_Value); }
};

template <class T> struct slist_class : public slist<T>
{
    slist_class(void) : slist<T>(0) {}
};
}

#endif
