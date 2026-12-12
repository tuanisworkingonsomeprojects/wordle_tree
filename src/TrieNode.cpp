#include "TrieNode.hpp"


void TrieNode::setValue(const unsigned char value) {
    _value = value;
}

void TrieNode::setNextNodes(std::unordered_map<unsigned char, TrieNode*> nextNodes) {
    _nextNodes = nextNodes;
}


unsigned char TrieNode::getValue() {
    return _value;
}

std::unordered_map<unsigned char, TrieNode*> TrieNode::getNextNodes() {
    return _nextNodes;
}

TrieNode* TrieNode::getNextNode(const unsigned char value) {
    auto it = _nextNodes.find(value);
    if (it != _nextNodes.end()) {
        return it->second;
    }
    return nullptr;
}

