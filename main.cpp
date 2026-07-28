#include "trie.hpp"

#include <string>

#include <fstream>
#include <sstream>

static void promt() 
{
    std::cout << "Next input please:\n > ";
}

int main() 
{

    trie<std::string> t;
    std::fstream file {"db.txt"};
    if (!file.is_open()) return 0;

    for (std::string line; getline(file, line);) 
    {
        std::istringstream stream_line {line};
        t.insert(std::istream_iterator<std::string> {stream_line}, {});
    }
    
    promt();
    for (std::string line; getline(std::cin, line);) 
    {
        std::istringstream stream_line {line};
        if (auto res {t.subtrie(std::istream_iterator<std::string> {stream_line}, {})}; res)
        {
            std::cout << "Suggestions:\n";
            res->get().print();
        }
        else 
        {
            std::cout << "No suggestions found.\n";
        }

        std::cout << "-----------------------\n";
        promt();
    }

    return 0;
}