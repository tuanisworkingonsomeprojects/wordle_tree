#include "TrieNodeFile.hpp"
#include <queue>



// Function to find a TrieNodeFile with a specific value and fileOffset starting from the current node using BFS
TrieNodeFile* TrieNodeFile::getTrieNodeFileFromCurrent(const unsigned char value, uint64_t fileOffset) {
    
    std::queue<TrieNodeFile*> nodeQueue;
    nodeQueue.push(this);

    while (!nodeQueue.empty()) {
        TrieNodeFile* currentNode = nodeQueue.front();
        nodeQueue.pop();

        if (currentNode->getValue() == value && currentNode->getFileOffset() == fileOffset) {
            return currentNode;
        }

        for (const auto& nextNodePair : currentNode->getNextNodes()) {
            TrieNodeFile* nextNode = static_cast<TrieNodeFile*>(nextNodePair.second);
            nodeQueue.push(nextNode);
        }

        if (currentNode->getParent() != nullptr) {
            TrieNodeFile* parentNode = static_cast<TrieNodeFile*>(currentNode->getParent());
            nodeQueue.push(parentNode);
        }
    }

    return nullptr; // Node not found
}