#pragma once
#include "TrieNode.hpp"
#include <vector>

class Trie {
    private:
        std::unordered_map<unsigned char, TrieNode*> _roots;
        void                                         _setRoots(std::unordered_map<unsigned char, TrieNode*> roots);
        const std::unordered_map<unsigned char, TrieNode*>& _getRoots() const;
        bool                                         _hasRoot(const unsigned char value);
        TrieNode*                                    _getRoot(const unsigned char value);
        void                                         _insertRoot(const unsigned char value, bool isEndOfWord = false);



    public:
        Trie(): _roots() {}
        Trie(std::unordered_map<unsigned char, TrieNode*> roots): _roots(roots) {}
        

        

        

};