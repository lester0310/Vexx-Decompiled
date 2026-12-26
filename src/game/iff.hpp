#ifndef GAME_IFF_HPP
#define GAME_IFF_HPP
#pragma interface "iff.hpp"

struct IffNode;
class Iff;
extern "C" void exitForm__3IffFv(Iff* self);

// Reader of files made of nested forms and chunks.
class Iff {
public:
    Iff(int);
    Iff(const char* name);
    ~Iff();
    void init();
    void destroy();
    int open(const char* name, int report);
    int open(const char* name, const void* source);
    void close();
    int fileLength();
    int seekForm(const char* name, int report);
    int seekFirstForm(const char* name, int report);
    int seekNextForm(const char* name, int report);
    void exitForm();
    int seekChunk(const char* name, int report);
    int seekFirstChunk(const char* name, int report);
    int seekNextChunk(const char* name, int report);
    void exitChunk();
    void readU8(unsigned char* to, int count);
    void readS8(signed char* to, int count);
    void readS16(short* to, int count);
    void readU16(unsigned short* to, int count);
    void readS32(int* to, int count);
    void readU32(unsigned int* to, int count);
    void readU64(unsigned long long* to, int count);
    void readF32(float* to, int count);
    void readString(char* to, int count);
    int readMisc(void* to, int size);
    int chunkLength();
    static const char* u32ToString(unsigned int id);
    static unsigned int stringToU32(const char* text) __asm__("stringToU32__3IffFPCc");
    void pushCurrentNode() __asm__("pushCurrentNode__3IffFv");

    char* fileName;
    void* stream;
    IffNode* nodes;        // 8
    int count;
    int position;        // 16: in the file
    int current;         // index of the node
    int stack[256];      // 24: open forms
    int depth;           // 1048
    const char* data;    // 1052: when read from memory
    const char* cursor;
};

#endif
