#pragma once
#include <string>
#include <fstream>


class DiskDirtySlot {
    private:
        uint64_t _offset;
        uint32_t _size;
        DiskDirtySlot* _next;
        DiskDirtySlot* _prev;

    public:
        DiskDirtySlot(uint64_t offset, uint32_t size): _offset(offset), _size(size), _next(nullptr), _prev(nullptr) {}

        uint64_t getOffset() const { return _offset; }
        uint32_t getSize()   const { return _size; }

        DiskDirtySlot* getNext() const { return _next; }
        DiskDirtySlot* getPrev() const { return _prev; }

        void setNext(DiskDirtySlot* next) { _next = next; }
        void setPrev(DiskDirtySlot* prev) { _prev = prev; } 
        void setOffset(uint64_t offset)   { _offset = offset; }
        void setSize(uint32_t size)       { _size = size; }
};

class SpaceAllocResponse {
    private:
        bool _needsCompaction;
        std::unordered_map<unsigned char, std::pair<uint64_t, uint64_t>> relocationMap; // key: character, value: pair<oldOffset, newOffset>
        uint64_t _offset; // offset of the allocated space for the new node

    public:
        SpaceAllocResponse(bool needsCompaction, std::unordered_map<unsigned char, std::pair<uint64_t, uint64_t>> relocationMap, uint64_t offset): _needsCompaction(needsCompaction), relocationMap(relocationMap), _offset(offset) {}

        bool     getNeedsCompaction() const { return _needsCompaction; }
        uint64_t getOffset()          const { return _offset; }

        // The second "const" means that calling this function will not modify the relocationMap, and the first "const" means that the returned reference cannot be used to modify the relocationMap. 
        // This is a common practice to ensure that the internal state of an object is not modified unexpectedly.
        const std::unordered_map<unsigned char, std::pair<uint64_t, uint64_t>>& getRelocationMap() const { return relocationMap; }
        
};


class FileManager {
    private:
        std::string              _filePath;
        std::ifstream            _fileStream;
        std::vector<std::string> _lines;

    public:
        FileManager(const std::string& filePath): _filePath(filePath), _fileStream(filePath) {
            if (!_fileStream.is_open()) {
                throw std::runtime_error("Failed to open file: " + filePath);
            }
        }

        std::string getFilePath() const { return _filePath; }
        std::ifstream& getFileStream()  { return _fileStream; }



        
};