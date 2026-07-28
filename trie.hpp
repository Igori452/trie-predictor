#pragma once

#include <map>
#include <vector>

#include <initializer_list>
#include <optional>

#include <functional>
#include <iterator>

#include <iostream>

#include <algorithm>

template<typename T>
class trie 
{

    private:
        size_t count;
        std::map<T, trie> tries;

    public:
        trie();

        template<typename It>
        void insert(It it, It end_it);

        template<typename C>
        void insert(const C& container);

        template<typename I>
        void insert(const std::initializer_list<I>& il);

        template<typename It>
        std::optional<std::reference_wrapper<const trie>> subtrie(It it, It end_it) const;

        template<typename C>
        std::optional<std::reference_wrapper<const trie>> subtrie(const C& container) const;

        template<typename I>
        std::optional<std::reference_wrapper<const trie>> subtrie(const std::initializer_list<I>& il) const;

        void print(std::vector<T>& container) const;
        void print() const;
};

template<typename T>
trie<T>::trie() : count(0) {}

template<typename T>
template<typename It>
void trie<T>::insert(It it, It end_it) 
{
    if (it == end_it) return;
    tries[*it].count += 1;
    tries[*it].insert(std::next(it), end_it);
}

template<typename T>
template<typename C>
void trie<T>::insert(const C& container) 
{
    this->insert(std::begin(container), std::end(container));
}

template<typename T>
template<typename I>
void trie<T>::insert(const std::initializer_list<I>& il) 
{
    this->insert(std::begin(il), std::end(il));
}

template<typename T>
template<typename It>
std::optional<std::reference_wrapper<const trie<T>>> trie<T>::subtrie(It it, It end_it) const 
{
    if (it == end_it) return std::ref(*this);
    auto found {tries.find(*it)};
    if (found == std::end(tries)) return {};
    return found->second.subtrie(std::next(it), end_it);
}

template<typename T>
template<typename C>
std::optional<std::reference_wrapper<const trie<T>>> trie<T>::subtrie(const C& container) const 
{
    return this->subtrie(std::begin(container), std::end(container));
}

template<typename T>
template<typename I>
std::optional<std::reference_wrapper<const trie<T>>> trie<T>::subtrie(const std::initializer_list<I>& il) const 
{
    return this->subtrie(std::begin(il), std::end(il));
}

template<typename T>
void trie<T>::print(std::vector<T>& container) const
{
    if (tries.empty()) 
    {
        std::copy(std::begin(container), std::end(container), std::ostream_iterator<T>{std::cout, " "});
        std::cout << "\n";
        return;
    }

    std::vector<std::reference_wrapper<const std::pair<const T, trie>>> sortedTries {};

    sortedTries.reserve(tries.size());

    std::transform(std::begin(tries), std::end(tries), std::back_inserter(sortedTries), [](const auto& obj){
        return std::ref(obj);
    });
    
    std::sort(std::begin(sortedTries), std::end(sortedTries), [](const auto& obj1, const auto& obj2){
        return (obj1.get().second.count > obj2.get().second.count);
    });

    for (const auto& p : sortedTries) 
    {
        container.push_back(p.get().first);
        p.get().second.print(container);
        container.pop_back();
    }
}

template<typename T>
void trie<T>::print() const
{
    std::vector<T> container {};
    this->print(container);
}