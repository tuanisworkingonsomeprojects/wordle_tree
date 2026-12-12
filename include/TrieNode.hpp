#pragma once
#include <cstdint>
#include <utility>
#include <unordered_map>


class TrieNode {
    private:
        unsigned char                                _value;
        bool                                         _isBegginingOfWord;
        bool                                         _isEndOfWord;
        std::unordered_map<unsigned char, TrieNode*> _nextNodes;
        TrieNode*                                    _parent;



    public:
        TrieNode(): _value('\0'), _isBegginingOfWord(false), _isEndOfWord(false), _nextNodes(), _parent(nullptr) {}
    
        TrieNode(const unsigned char value, const bool isEndOfWord): _value(value), _isBegginingOfWord(false), _isEndOfWord(isEndOfWord), _nextNodes(), _parent(nullptr) {}
        TrieNode(const unsigned char value, const bool isBegginingOfWord, const bool isEndOfWord): _value(value), _isBegginingOfWord(isBegginingOfWord), _isEndOfWord(isEndOfWord), _nextNodes(), _parent(nullptr) {}

        void setValue(const unsigned char value);
        void setNextNodes(std::unordered_map<unsigned char, TrieNode*> nextNodes);
        void setParent(TrieNode* parent) { _parent = parent; }
        void setBegginingOfWord(bool isBegginingOfWord) { _isBegginingOfWord = isBegginingOfWord; }


        virtual void insertNextNode(const unsigned char value, const bool isBegginingOfWord, const bool isEndOfWord) {
            _nextNodes[value] = new TrieNode(value, isBegginingOfWord, isEndOfWord);
            _nextNodes[value]->setParent(this);
        }

        virtual void insertNextNode(TrieNode* node) {
            _nextNodes[node->getValue()] = node;
            node->setParent(this);
        }

        void setNextNode(TrieNode* node) {
            _nextNodes[node->getValue()] = node;
            node->setParent(this);
        }

        unsigned char                                       getValue();

        // By returning a reference and set const, we can avoid copying the unordered_map and prevent modification of the returned map. (reduce memory usage and improve performance)
        const std::unordered_map<unsigned char, TrieNode*>& getNextNodes() const;
        TrieNode*                                           getNextNode(const unsigned char value);
        TrieNode*                                           getParent() { return _parent; }

        
        void setEndOfWord(bool isEndOfWord) { _isEndOfWord = isEndOfWord; }
        bool isBegginingOfWord() const { return _isBegginingOfWord; }
        bool isEndOfWord() const { return _isEndOfWord; }
        
};
