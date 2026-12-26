#ifndef GAME_TREE_FILE_HPP
#define GAME_TREE_FILE_HPP
// CTreeFile: one large file on the disc that holds many game files. Class and method names are from the PS2 build; member names are descriptive.
// Include it after x_std::string.
#include "game/library_vector.hpp"

// One game file in it
struct CFileEntry {
    CFileEntry(unsigned int nameCrc = 0) {
        m_offset = 0;
        m_length = 0;
        m_nameCrc = nameCrc;
        unknown12 = 0;
    }

    int m_offset;            // 0
    int m_length;            // 4
    unsigned int m_nameCrc;  // 8: the entries are sorted by it
    int unknown12;
};
LIBRARY_VECTOR(CFileEntries, CFileEntry, "Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__", "Q25x_std23allocator_10CFileEntry_",
               "10CFileEntry");

class CTreeFile {
public:
    CTreeFile(const char* fileName);
    CTreeFile(const void* data);  // a tree file that is in memory already
    int FindFileByName(const char* name) const;

    x_std::string m_name;    // 0
    CFileEntries m_entries;  // 4
    const void* m_data;      // 20: 0 for a file on the disc
};

#endif
