/*
 ST DAC for C++
 (c) 2023 Serguei Tarassov <serge@arbinada.com>
 */
#pragma once

#include <string>
#include <list>
#include <map>
#include <memory>
#include "utils/string_utils.hpp"
#include "stdac/exceptions.hpp"

namespace stdac
{

/*
 * named_collection
 */

class value_not_found_exception : public stdac::exception
{
public:
    value_not_found_exception(const std::string& name)
        : stdac::exception(strutils::format("Value not found. Name: {}", name))
    {}
};



template <
    class ValueType,
    class Allocator = std::allocator<ValueType>
>
class named_collection
{
public:
    using name_t = std::string;
    using data_t = std::map<name_t, ValueType>;
    using iterator = typename data_t::iterator;
    using const_iterator = typename data_t::const_iterator;
    using size_type = typename data_t::size_type;
public:
    named_collection()
        : named_collection(true)
    {}
    explicit named_collection(bool ignore_case)
        : m_ignore_case(ignore_case)
    {}
    named_collection(const named_collection&) = default;
    named_collection& operator =(const named_collection&) = default;
    named_collection(named_collection&&) = default;
    named_collection& operator =(named_collection&&) = default;
    virtual ~named_collection() {}
public:
    void clear() { m_data.clear(); }
    ValueType& operator[](const name_t& name) { return m_data[make_key(name)]; }
    iterator erase(const name_t& name)
    {
        iterator it = find(name);
        if (it == end())
            throw value_not_found_exception(name);
        return m_data.erase(it);
    }
public:
    iterator begin() noexcept(true) { return m_data.begin(); }
    iterator end()   noexcept(true) { return m_data.end(); }
    const_iterator cbegin() const noexcept(true) { return m_data.cbegin(); }
    const_iterator cend()   const noexcept(true) { return m_data.cend(); }
    size_type size() const { return m_data.size(); }
    const_iterator find(const name_t& name) const { return m_data.find(make_key(name)); }
    iterator find(const name_t& name) { return m_data.find(make_key(name)); }
    ValueType& at(const name_t& name)
    {
        try
        {
            return m_data.at(make_key(name));
        }
        catch(std::out_of_range&)
        {
            throw value_not_found_exception(name);
        }
    }
protected:
    name_t make_key(const name_t& name) { return m_ignore_case ? strutils::to_lower(name) : name; }
protected:
    data_t m_data;
    bool   m_ignore_case = true;
};

/*
 * unique_indexed_list
 */
template <
    class T,
    std::string (T::*IndexByFunc)(void) const = &T::name
>
class unique_indexed_list
{
public:
    using data_item_t = std::unique_ptr<T>;
    using data_t      = std::list<std::unique_ptr<T>>;
    using index_t     = std::map<std::string, typename data_t::iterator>;

protected:
    struct iterator_wrapper
    {
        using iterator_category = std::forward_iterator_tag;
        using difference_type   = std::ptrdiff_t;
        using value_type        = T;
        using pointer           = T*;
        using reference         = T&;

        iterator_wrapper(typename data_t::iterator it)
            : m_it(it)
        {}
        reference operator*() const { return *(m_it->get()); }
        pointer operator->() { return m_it->get(); }

        iterator_wrapper& operator++() { m_it++; return *this; }
        iterator_wrapper operator++(int) { iterator_wrapper tmp = *this; ++(*this); return tmp; }

        friend bool operator== (const iterator_wrapper& a, const iterator_wrapper& b) { return a.m_it == b.m_it; }
        friend bool operator!= (const iterator_wrapper& a, const iterator_wrapper& b) { return a.m_it != b.m_it; }
    private:
        typename data_t::iterator m_it;
    };

public:
    using size_type      = typename data_t::size_type;
    using iterator       = iterator_wrapper;
    using const_iterator = iterator_wrapper;
public:
    const index_t& names() const { return m_index; }
public:
    unique_indexed_list()
        : unique_indexed_list(true)
    {}
    explicit unique_indexed_list(bool ignore_case)
        : m_ignore_case(ignore_case)
    {}
    unique_indexed_list(const unique_indexed_list&) = default;
    unique_indexed_list& operator =(const unique_indexed_list&) = default;
    unique_indexed_list(unique_indexed_list&&) = default;
    unique_indexed_list& operator =(unique_indexed_list&&) = default;
    virtual ~unique_indexed_list() {}
public:
    virtual void clear()
    {
        m_index.clear();
        m_data.clear();
    }

    bool contains(const std::string& name) const
    {
        return m_index.find(to_key(name)) != m_index.end();
    }

    constexpr void resize(size_type count)
    {
        m_data.resize(count);
    }

    iterator erase(iterator it)
    {
        std::string name = (*it.*IndexByFunc)();
        return erase(name);
    }

    iterator erase(const std::string& name)
    {
        auto name_it = m_index.find(to_key(name));
        if (name_it == m_index.end())
            throw stdac::exception(strutils::format("Item not found. Name: {}", name));
        auto data_it = name_it->second;
        m_index.erase(name_it);
        return iterator_wrapper(m_data.erase(data_it));
    }

    const_iterator find(const std::string& name) const
    {
        typename index_t::const_iterator it = m_index.find(to_key(name));
        return it == m_index.cend() ? m_data.cend() : it->second;
    }

    iterator find(const std::string& name)
    {
        typename index_t::iterator it = m_index.find(to_key(name));
        return it == m_index.end() ? m_data.end() : it->second;
    }

    const T& front() const { return *(m_data.front()); }
    const T& back()  const { return *(m_data.back()); }
    T& front() { return *(m_data.front()); }
    T& back()  {return *(m_data.back()); }

    void push_back(data_item_t obj)
    {
        std::string name = (*obj.*IndexByFunc)();
        if (contains(name))
            throw stdac::exception(strutils::format("Duplicate name: {}", name));
        m_index.insert({ to_key(name), m_data.insert(m_data.end(), std::move(obj)) });
    }

    template<class ExtT, typename ... Args>
    void push_back(Args&& ... args)
    {
        push_back(std::make_unique<ExtT>(std::forward<Args>(args)...));
    }

public:
    iterator       begin()        { return m_data.begin();  }
    const_iterator cbegin() const { return m_data.cbegin(); }
    iterator       end()          { return m_data.end();    }
    const_iterator cend()   const { return m_data.cend();   }

public:
    bool ignore_case() const { return m_ignore_case; }
    constexpr inline size_type npos() const { return -1; }
    size_type size() const { return m_data.size(); }

private:
    std::string to_key(const std::string& name) const
    {
        if (m_ignore_case)
            return strutils::to_upper(name);
        return name;
    }

protected:
    data_t  m_data;
    index_t m_index;
    bool    m_ignore_case = true;
};


}
