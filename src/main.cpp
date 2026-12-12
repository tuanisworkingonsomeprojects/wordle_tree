#include <iostream>

#include "TrieNodeFile.hpp"



int main() {

    TrieNodeFile node('a', true, "test.txt", 0, 0);

    std::cout << "Node value: " << node.getValue() << std::endl;
    std::cout << "Is end of word: " << node.isEndOfWord() << std::endl;
    std::cout << "File path: " << node.getFilePath() << std::endl;
    std::cout << "File offset: " << node.getFileOffset() << std::endl;
    std::cout << "Parent offset: " << node.getParentOffset() << std::endl;   
    std::cout << "Dirty: " << node.getDirty() << std::endl;
    std::cout << "Node size: " << node.getNodeSize() << std::endl;
    std::cout << "Size of 'a': " << sizeof('a') << std::endl;

    return 0;
}