// Vexx (GJXP51) - Dolphin SDK: DVD file system
// Range: 0x800215C8 - 0x80021CF4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

struct DiskEntry {
    u32 nameOffset;                     // the top byte is set for a directory
    u32 position;                       // or parent directory
    u32 length;                         // or first entry after the directory
};
struct BootInfo {
    u8 unknown0[56];
    DiskEntry* entries;                 // 56
};
struct DvdCommand {
    DvdCommand* next;
    DvdCommand* previous;
    u32 command;
    s32 state;                          // 12
    u8 unknown16[32];
};
struct DvdFile {
    DvdCommand command;                 // 0
    u32 startAddress;                   // 48
    u32 length;                         // 52
    void (*callback)(s32 result, DvdFile* file); // 56
};
typedef void (*DvdFileCallback)(s32 result, DvdFile* file);
typedef void (*DvdCommandCallback)(s32 result, DvdCommand* command);

extern "C" {
extern BootInfo* lbl_80320390;
extern DiskEntry* lbl_80320394;
extern char* lbl_80320398;              // names
extern u32 lbl_8032039C;                // entry count
extern u32 lbl_803203A0;                // current directory
extern u32 lbl_803203A4;                // long file names are allowed

int fn_8003A638(int character);
void fn_80032674(const char* file, int line, const char* message, ...);
int fn_80023794(DvdCommand* command, void* address, s32 length, s32 offset, DvdCommandCallback callback, s32 priority);
s32 fn_80023E54(DvdCommand* command);
int fn_80021B40(char* path, u32 size);
static void fn_80021CC4(s32 result, DvdCommand* command);

#define IS_DIRECTORY(entry) ((lbl_80320394[entry].nameOffset & 0xFF000000) == 0 ? 0 : 1)
#define ENTRY_NAME(entry) (lbl_80320398 + (lbl_80320394[entry].nameOffset & ~0xFF000000))

// 0x800215C8
void fn_800215C8() {
    lbl_80320390 = (BootInfo*)0x80000000;
    lbl_80320394 = lbl_80320390->entries;
    if (lbl_80320394) {
        lbl_8032039C = lbl_80320394[0].length;
        lbl_80320398 = (char*)&lbl_80320394[lbl_8032039C];
    }
}

static inline int isSame(const char* path, const char* name) {
    while (*name != 0) {
        if (fn_8003A638(*path++) != fn_8003A638(*name++))
            return 0;
    }
    if (*path == '/' || *path == 0)
        return 1;
    return 0;
}

// 0x80021600: finds the entry number of a path
s32 fn_80021600(const char* path) {
    const char* end;
    int isDirectory;
    s32 length;
    u32 directory;
    u32 i;
    const char* start = path;
    const char* extension;
    int illegal;
    int hasExtension;
    char* name;
    directory = lbl_803203A0;
    while (1) {
        if (*path == 0) {
            return (s32)directory;
        } else if (*path == '/') {
            directory = 0;
            path++;
            continue;
        } else if (*path == '.') {
            if (path[1] == '.') {
                if (path[2] == '/') {
                    directory = lbl_80320394[directory].position;
                    path += 3;
                    continue;
                } else if (path[2] == 0) {
                    return (s32)lbl_80320394[directory].position;
                }
            } else if (path[1] == '/') {
                path += 2;
                continue;
            } else if (path[1] == 0) {
                return (s32)directory;
            }
        }
        if (lbl_803203A4 == 0) {
            hasExtension = 0;
            illegal = 0;
            for (end = path; *end != 0 && *end != '/'; end++) {
                if (*end == '.') {
                    if (end - path > 8 || hasExtension == 1) {
                        illegal = 1;
                        break;
                    }
                    extension = end + 1;
                    hasExtension = 1;
                } else if (*end == ' ') {
                    illegal = 1;
                }
            }
            if (hasExtension == 1 && end - extension > 3)
                illegal = 1;
            if (illegal)
                fn_80032674("dvdfs.c", 376,
                            "DVDConvertEntrynumToPath(possibly DVDOpen or DVDChangeDir or DVDOpenDir): specified directory "
                            "or file (%s) doesn't match standard 8.3 format. This is a temporary restriction and will be "
                            "removed soon\n",
                            start);
        } else {
            for (end = path; *end != 0 && *end != '/'; end++)
                ;
        }
        isDirectory = (*end == 0) ? 0 : 1;
        length = end - path;
        for (i = directory + 1; i < lbl_80320394[directory].length;
             i = IS_DIRECTORY(i) ? lbl_80320394[i].length : i + 1) {
            if (IS_DIRECTORY(i) == 0 && isDirectory == 1)
                continue;
            name = ENTRY_NAME(i);
            if (isSame(path, name) == 1)
                goto next;
        }
        return -1;
    next:
        if (!isDirectory)
            return (s32)i;
        directory = i;
        path += length + 1;
    }
}

// 0x800218F4
int fn_800218F4(const char* name, DvdFile* file) {
    s32 entry;
    char directory[128];
    entry = fn_80021600(name);
    if (entry < 0) {
        fn_80021B40(directory, 128);
        fn_800325F4("Warning: DVDOpen(): file '%s' was not found under %s.\n", name, directory);
        return 0;
    }
    if (IS_DIRECTORY(entry))
        return 0;
    file->startAddress = lbl_80320394[entry].position;
    file->length = lbl_80320394[entry].length;
    file->callback = 0;
    file->command.state = 0;
    return 1;
}

// 0x800219BC
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDClose(DvdFile* file) {
    fn_80023E54(&file->command);
    return 1;
}

static inline u32 copyName(char* to, const char* from, u32 size) {
    u32 i = size;
    while (i > 0 && *from != 0) {
        *to++ = *from++;
        i--;
    }
    return size - i;
}

// 0x800219E0
static u32 fn_800219E0(u32 entry, char* path, u32 size) {
    char* name;
    u32 position;
    if (entry == 0)
        return 0;
    name = ENTRY_NAME(entry);
    position = fn_800219E0(lbl_80320394[entry].position, path, size);
    if (position == size)
        return position;
    path[position++] = '/';
    position += copyName(path + position, name, size - position);
    return position;
}

static inline int entryToPath(s32 entry, char* path, u32 size) {
    u32 position;
    position = fn_800219E0(entry, path, size);
    if (position == size) {
        path[size - 1] = 0;
        return 0;
    }
    if (IS_DIRECTORY(entry)) {
        if (position == size - 1) {
            path[position] = 0;
            return 0;
        }
        path[position++] = '/';
    }
    path[position] = 0;
    return 1;
}

// 0x80021B40: the path of the current directory
int fn_80021B40(char* path, u32 size) { return entryToPath((s32)lbl_803203A0, path, size); }

// 0x80021C04
int fn_80021C04(DvdFile* file, void* address, s32 length, s32 offset, DvdFileCallback callback, s32 priority) {
    if (!(0 <= offset && offset < file->length))
        fn_80032674("dvdfs.c", 739, "DVDReadAsync(): specified area is out of the file  ");
    if (!(0 <= offset + length && offset + length < file->length + 32))
        fn_80032674("dvdfs.c", 745, "DVDReadAsync(): specified area is out of the file  ");
    file->callback = callback;
    fn_80023794(&file->command, address, length, (s32)(file->startAddress + offset), fn_80021CC4, priority);
    return 1;
}

// 0x80021CC4
static void fn_80021CC4(s32 result, DvdCommand* command) {
    DvdFile* file = (DvdFile*)command;
    if (file->callback)
        file->callback(result, file);
}
}
