#pragma once
#include "TrieNode.hpp"
#include "FileManager.hpp"
#include <string>
#include <utility>

class TrieNodeFile: public TrieNode {
    private:
        std::string  _filePath;
        FileManager* _fileManager;
        uint64_t     _fileOffset;
        uint64_t     _parentOffset;
        bool         _dirty;
        uint32_t     _nodeSize;

    public:
        TrieNodeFile(): TrieNode(), _filePath(""), _fileOffset(0), _parentOffset(0), _dirty(false), _nodeSize(0), _fileManager(nullptr) {}
        TrieNodeFile(
            const unsigned char value, 
            const bool          isBegginingOfWord, 
            const bool          isEndOfWord, 
            const std::string&  filePath, 
            const uint64_t      fileOffset, 
            const uint64_t      parentOffset
        ): TrieNode(value, isBegginingOfWord, isEndOfWord), _filePath(filePath), _fileOffset(fileOffset), _parentOffset(parentOffset), _dirty(false), _nodeSize(sizeof(this)), _fileManager(nullptr) {}


        void setFilePath(const std::string& filePath) { _filePath = filePath; _nodeSize = sizeof(this); }

        void setFileManager()                         { _fileManager = new FileManager(_filePath); _nodeSize = sizeof(this);}
        void setFileManager(FileManager* fileManager) { _fileManager = fileManager; _nodeSize = sizeof(this);}

        FileManager* getFileManager() const { return _fileManager; }

        void setFileOffset(const uint64_t fileOffset)     { _fileOffset = fileOffset; }
        void setParentOffset(const uint64_t parentOffset) { _parentOffset = parentOffset; }
        void setDirty(const bool dirty)                   { _dirty = dirty; }
        void setNodeSize(const uint32_t nodeSize)         { _nodeSize = nodeSize; }

        std::string getFilePath()     const { return _filePath; }
        uint64_t    getFileOffset()   const { return _fileOffset; }
        uint64_t    getParentOffset() const { return _parentOffset; }
        bool        getDirty()        const { return _dirty; }
        uint32_t    getNodeSize()     const { return _nodeSize; }

        void insertNextNode(const unsigned char value, const bool isBegginingOfWord, const bool isEndOfWord) {

            setNextNode(new TrieNode(value, isBegginingOfWord, isEndOfWord));

            TrieNodeFile* nextNodeFile = static_cast<TrieNodeFile*>(getNextNode(value));

            nextNodeFile->setFilePath(_filePath);
            nextNodeFile->setFileManager(this->_fileManager); // Share the same FileManager instance with the parent node
        }

        TrieNodeFile* getTrieNodeFileFromCurrent(const unsigned char value, uint64_t fileOffset);
        
};