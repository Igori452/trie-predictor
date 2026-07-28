#include "trie.hpp"

#include <string>

int main() 
{

    trie<std::string> t;
    t.insert({"hi", "how", "are", "you"});
    t.insert({"hi", "i", "am", "great", "thanks"});
    t.insert({"what", "are", "you", "doing"});
    t.insert({"i", "am", "watching", "a", "movie"});
    t.insert({"i", "am", "smart"});

    std::cout << "Record sentences:\n";
    t.print();

    std::cout << "\npossible suggestions after \"hi\":\n";
    if (auto res {t.subtrie({"hi"})}; res)
    {
        res->get().print();
    }

    std::cout << "\npossible suggestions after \"i am\":\n";
    if (auto res {t.subtrie({"i", "am"})}; res)
    {
        res->get().print();
    }

    return 0;
}