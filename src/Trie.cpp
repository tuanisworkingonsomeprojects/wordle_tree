#include "Trie.hpp"

void Trie::_setRoots(std::unordered_map<unsigned char, TrieNode*> roots) {
    _roots = roots;
}

bool Trie::_hasRoot(const unsigned char value) {
    return _roots.find(value) != _roots.end();
}

void Trie::_insertRoot(const unsigned char value, bool isEndOfWord) {
    _roots[value] = new TrieNode(value, isEndOfWord);
}