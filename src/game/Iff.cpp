// Iff (0x800B3150-0x800B4184): reader of files made of nested forms and chunks, from a stream or from memory.
// INFERRED: the file name, from the class.
// Method names and argument types are from the PS2 release; field names are guesses.
// One form or chunk; parent, next and child are indices, -1 for none.
struct IffNode {
    unsigned int id;
    int parent;
    int next;
    int child;
    int offset;
    int length;  // -1 for a form

    IffNode() { Clear(); }
    ~IffNode() { Clear(); }
    void Clear();
};

#pragma implementation "iff.hpp"
#include "game/iff.hpp"

extern "C" {
void Fatal__FPCce(const char* format, ...);
char* x_strcpy__FPcPCc(char* to, const char* from);
unsigned int x_strlen__FPCc(const char* text);
void x_memcpy_pointer(void* to, const void* from, int size);
void* x_memset__FPvii(void* to, int value, int size);
unsigned int ToBigEndian__FUi(unsigned int value);
extern void* (*_STDIO_Open)(const char* name, const char* mode);
extern int (*_STDIO_Seek)(void* stream, int offset, int origin);
extern int (*_STDIO_Read)(void* stream, void* to, int size);  // read
extern int (*_STDIO_Close)(void* stream);
char str_428[8];  // text of u32ToString. INFERRED: the length; it uses 5
}

enum {
    kForm = -1,             // IffNode::length of a form
    kSwapped = 0x53574150   // "SWAP": the count of nodes follows
};

inline Iff::Iff(int) { init(); }

inline Iff::Iff(const char* name) {
    init();
    open(name, 1);
}

inline Iff::~Iff() { destroy(); }

inline void Iff::init() {
    fileName = 0;
    stream = 0;
    nodes = 0;
    data = 0;
    cursor = 0;
    count = 0;
    position = 0;
    current = 0;
    x_memset__FPvii(stack, 0, sizeof(stack));
    depth = 0;
}

void Iff::destroy() {
    if (nodes)
        delete[] nodes;
    nodes = 0;
    if (stream)
        _STDIO_Close(stream);
    stream = 0;
    delete[] fileName;
    fileName = 0;
    init();
}

int Iff::open(const char* name, int report) {
    destroy();
    int result = 0;
    fileName = new char[x_strlen__FPCc(name) + 1];
    x_strcpy__FPcPCc(fileName, name);
    stream = _STDIO_Open(name, "rb");
    if (!stream) {
        if (report)
            Fatal__FPCce("Iff::Iff open '%s' = %d", fileName, stream);
    } else {
        result = 1;
        if (_STDIO_Read(stream, &count, sizeof(count)) != sizeof(count)) {
            if (report)
                Fatal__FPCce("Iff::Iff(char *) read m_numberOfArrayElements (%s)", fileName);
            else
                result = 0;
        }
        if (result) {
            if (count == kSwapped) {
                if (_STDIO_Read(stream, &count, sizeof(count)) != sizeof(count))
                    Fatal__FPCce("Iff::Iff(char *) read m_numberOfArrayElements (%s)", fileName);
            }
            nodes = new IffNode[count];
            if (_STDIO_Read(stream, nodes, count * sizeof(IffNode)) != static_cast<int>(count * sizeof(IffNode)))
                Fatal__FPCce("Iff::Iff(char *) read iff table for file '%s'", fileName);
            position = 0;
        }
    }
    return result;
}

int Iff::open(const char* name, const void* source) {
    if (!source)
        return 0;
    destroy();
    fileName = new char[x_strlen__FPCc(name) + 1];
    x_strcpy__FPcPCc(fileName, name);
    data = static_cast<const char*>(source);
    cursor = data;
    x_memcpy_pointer(&count, cursor, sizeof(count));
    cursor += sizeof(count);
    if (count == kSwapped) {
        x_memcpy_pointer(&count, cursor, sizeof(count));
        cursor += sizeof(count);
    }
    nodes = new IffNode[count];
    x_memcpy_pointer(nodes, cursor, count * sizeof(IffNode));
    cursor += count * sizeof(IffNode);
    position = 0;
    return 1;
}

inline void Iff::close() { destroy(); }

inline int Iff::fileLength() {
    int result = 0;
    for (int i = 0; i < count; i++) {
        int end = nodes[i].offset + nodes[i].length;
        if (end > result)
            result = end;
    }
    return result;
}

int Iff::seekForm(const char* name, int report) {
    int found = 0;
    int wrapped = 0;
    unsigned int id = stringToU32(name);
    if (current < 0)
        current = nodes[stack[depth - 1]].child;
    if (current >= 0) {
        int i = current;
        if (i >= 0) {
            do {
                int next = nodes[i].next;
                if (nodes[i].length == kForm && nodes[i].id == id) {
                    current = i;
                    pushCurrentNode();
                    found = 1;
                    current = nodes[i].child;
                    break;
                }
                if (next < 0 && !wrapped) {
                    wrapped = 1;
                    next = nodes[stack[depth - 1]].child;
                }
                i = next;
            } while (i >= 0);
        }
    }
    if (!found && report)
        Fatal__FPCce("!seekForm '%s' (%s)", name, fileName);
    return found;
}

inline int Iff::seekFirstForm(const char* name, int report) {
    unsigned int id = stringToU32(name);
    int found = 0;
    if (depth >= 0) {
        int i = nodes[stack[depth - 1]].child;
        if (i >= 0) {
            do {
                int next = nodes[i].next;
                if (nodes[i].length == kForm && nodes[i].id == id) {
                    current = i;
                    pushCurrentNode();
                    found = 1;
                    current = nodes[i].child;
                    break;
                }
                i = next;
            } while (i >= 0);
        }
    }
    if (!found && report)
        Fatal__FPCce("!seekFirstForm '%s' (%s)", name, fileName);
    return found;
}

inline int Iff::seekNextForm(const char* name, int report) {
    unsigned int id = stringToU32(name);
    int found = 0;
    if (current >= 0) {
        int i = current;
        if (i >= 0) {
            do {
                int next = nodes[i].next;
                if (nodes[i].length == kForm && nodes[i].id == id) {
                    current = i;
                    pushCurrentNode();
                    found = 1;
                    current = nodes[i].child;
                    break;
                }
                i = next;
            } while (i >= 0);
        }
    }
    if (!found && report)
        Fatal__FPCce("!seekNextForm '%s' (%s)", name, fileName);
    return found;
}

inline void Iff::exitForm() { exitForm__3IffFv(this); }

int Iff::seekChunk(const char* name, int report) {
    unsigned int id = stringToU32(name);
    int found = 0;
    int wrapped = 0;
    if (current < 0) {
        current = nodes[stack[depth - 1]].child;
        if (current < 0) {
            if (report)
                Fatal__FPCce("seekChunk('%s') end of data region (%s)", name, fileName);
            return 0;
        }
    }
    int i = current;
    int next = -1;
    while (i >= 0 && !found) {
        if (nodes[i].length != kForm && nodes[i].id == id) {
            current = i;
            position = nodes[i].offset;
            if (stream) {
                if (_STDIO_Seek(stream, position, 0))
                    Fatal__FPCce("Iff::seekChunk !seek to %d file position (%s)", position, fileName);
            } else {
                cursor = data + position;
            }
            found = 1;
        } else {
            next = nodes[i].next;
            if (next < 0) {
                if (wrapped)
                    break;
                if (nodes[stack[depth - 1]].parent < 0)
                    break;
                next = nodes[stack[depth - 1]].child;
                wrapped = 1;
            }
        }
        i = next;
    }
    if (!found && report)
        Fatal__FPCce("!seekChunk '%s' (%s)", name, fileName);
    return found;
}

int Iff::seekFirstChunk(const char* name, int report) {
    unsigned int id = stringToU32(name);
    int found = 0;
    if (depth >= 0) {
        int i = nodes[stack[depth - 1]].child;
        while (i >= 0) {
            int next = nodes[i].next;
            if (nodes[i].length != kForm && nodes[i].id == id) {
                current = i;
                position = nodes[i].offset;
                if (stream) {
                    if (_STDIO_Seek(stream, position, 0))
                        Fatal__FPCce("Iff::seekChunk !seek to %d file position (%s)", position, fileName);
                } else {
                    cursor = data + position;
                }
                found = 1;
                break;
            }
            i = next;
        }
    }
    if (!found && report)
        Fatal__FPCce("!seekFirstChunk '%s' (%s)", name, fileName);
    return found;
}

int Iff::seekNextChunk(const char* name, int report) {
    unsigned int id = stringToU32(name);
    int found = 0;
    if (current >= 0) {
        int i = current;
        while (i >= 0) {
            int next = nodes[i].next;
            if (nodes[i].length != kForm && nodes[i].id == id) {
                current = i;
                position = nodes[i].offset;
                if (stream) {
                    if (_STDIO_Seek(stream, position, 0))
                        Fatal__FPCce("Iff::seekChunk !seek to %d file position (%s)", position, fileName);
                } else {
                    cursor = data + position;
                }
                found = 1;
                break;
            }
            i = next;
        }
    }
    if (!found && report)
        Fatal__FPCce("!seekNextForm '%s' (%s)", name, fileName);
    return found;
}

inline void Iff::exitChunk() {
    if (nodes[current].length != kForm) {
        current = nodes[current].next;
        position = 0;
    } else {
        Fatal__FPCce("exitChunk !in chunk");
    }
}

// Name INFERRED (not recovered): describes what the code does.
inline void Iff::readS8(signed char* to, int count) { readMisc(to, count * sizeof(signed char)); }

inline void Iff::readU8(unsigned char* to, int count) { readMisc(to, count * sizeof(unsigned char)); }

inline void Iff::readS16(short* to, int count) { readMisc(to, count * sizeof(short)); }

inline void Iff::readU16(unsigned short* to, int count) { readMisc(to, count * sizeof(unsigned short)); }

inline void Iff::readS32(int* to, int count) { readMisc(to, count * sizeof(int)); }

inline void Iff::readU32(unsigned int* to, int count) { readMisc(to, count * sizeof(unsigned int)); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
inline void Iff::readU64(unsigned long long* to, int count) { readMisc(to, count * sizeof(unsigned long long)); }

inline void Iff::readF32(float* to, int count) { readMisc(to, count * sizeof(float)); }

inline void Iff::readString(char* to, int count) { readMisc(to, count * sizeof(char)); }

int Iff::readMisc(void* to, int size) {
    if (nodes[current].length != kForm) {
        if (position + size > nodes[current].offset + nodes[current].length)
            Fatal__FPCce("Iff::readMisc attempt to read past bounds (%s - chunk '%s')", fileName, u32ToString(nodes[current].id));
        if (stream) {
            int got = _STDIO_Read(stream, to, size);
            if (got != size)
                Fatal__FPCce("Iff::Iff(char *) only read %d / %d bytes (%s - chunk '%s')", got, size, fileName, u32ToString(nodes[current].id));
        } else {
            x_memcpy_pointer(to, cursor, size);
            cursor += size;
        }
        position += size;
    } else {
        Fatal__FPCce("readMisc not in a chunk (%s)", fileName);
    }
    return size;
}

// Name INFERRED (not recovered): describes what the code does.
void IffNode::Clear() {
    id = 0;
    parent = -1;
    next = -1;
    child = -1;
    offset = 0;
    length = -1;
}

inline int Iff::chunkLength() {
    if (!nodes || current < 0 || nodes[current].length == kForm)
        Fatal__FPCce("Iff::chunkLength !chunk (%s)", fileName);
    return nodes[current].length;
}

inline const char* Iff::u32ToString(unsigned int id) {
    id = ToBigEndian__FUi(id);
    str_428[0] = id;
    str_428[1] = id >> 8;
    str_428[2] = id >> 16;
    str_428[3] = id >> 24;
    str_428[4] = 0;
    return str_428;
}

// The messages of two inline functions of the class. The original linker kept the copies of a later file (engine_quaternion_spline_trees.cpp),
// which read them here.
extern "C" {
extern const char lbl_80267218[] = "Iff stack overflow (%d/%d) (%s)";
extern const char lbl_80267238[] = "Iff stack underflow (0/%d/%d)  (%s)";
}
