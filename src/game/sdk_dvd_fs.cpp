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

int tolower(int character);
void OSPanic(const char* file, int line, const char* message, ...);
int DVDReadAbsAsyncPrio(DvdCommand* command, void* address, s32 length, s32 offset, DvdCommandCallback callback, s32 priority);
s32 DVDCancel(DvdCommand* command);
int DVDGetCurrentDir(char* path, u32 size);
static void cbForReadAsync(s32 result, DvdCommand* command);

#define IS_DIRECTORY(entry) ((lbl_80320394[entry].nameOffset & 0xFF000000) == 0 ? 0 : 1)
#define ENTRY_NAME(entry) (lbl_80320398 + (lbl_80320394[entry].nameOffset & ~0xFF000000))

// 0x800215C8
// Name from the official library, identified by use; not in the PS2 symbols.
void __DVDFSInit() {
    lbl_80320390 = (BootInfo*)0x80000000;
    lbl_80320394 = lbl_80320390->entries;
    if (lbl_80320394) {
        lbl_8032039C = lbl_80320394[0].length;
        lbl_80320398 = (char*)&lbl_80320394[lbl_8032039C];
    }
}

static inline int isSame(const char* path, const char* name) {
    while (*name != 0) {
        if (tolower(*path++) != tolower(*name++))
            return 0;
    }
    if (*path == '/' || *path == 0)
        return 1;
    return 0;
}

// 0x80021600: finds the entry number of a path
// Name from the official library, identified by use; not in the PS2 symbols.
s32 DVDConvertPathToEntrynum(const char* path) {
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
                OSPanic("dvdfs.c", 376,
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
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDOpen(const char* name, DvdFile* file) {
    s32 entry;
    char directory[128];
    entry = DVDConvertPathToEntrynum(name);
    if (entry < 0) {
        DVDGetCurrentDir(directory, 128);
        OSReport("Warning: DVDOpen(): file '%s' was not found under %s.\n", name, directory);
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
    DVDCancel(&file->command);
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
// Name from the official library, identified by use; not in the PS2 symbols.
static u32 entryToPath(u32 entry, char* path, u32 size) {
    char* name;
    u32 position;
    if (entry == 0)
        return 0;
    name = ENTRY_NAME(entry);
    position = entryToPath(lbl_80320394[entry].position, path, size);
    if (position == size)
        return position;
    path[position++] = '/';
    position += copyName(path + position, name, size - position);
    return position;
}

static inline int DVDConvertEntrynumToPath(s32 entry, char* path, u32 size) {
    u32 position;
    position = entryToPath(entry, path, size);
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
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDGetCurrentDir(char* path, u32 size) { return DVDConvertEntrynumToPath((s32)lbl_803203A0, path, size); }

// 0x80021C04
// Name from the official library, identified by use; not in the PS2 symbols.
int DVDReadAsyncPrio(DvdFile* file, void* address, s32 length, s32 offset, DvdFileCallback callback, s32 priority) {
    if (!(0 <= offset && offset < file->length))
        OSPanic("dvdfs.c", 739, "DVDReadAsync(): specified area is out of the file  ");
    if (!(0 <= offset + length && offset + length < file->length + 32))
        OSPanic("dvdfs.c", 745, "DVDReadAsync(): specified area is out of the file  ");
    file->callback = callback;
    DVDReadAbsAsyncPrio(&file->command, address, length, (s32)(file->startAddress + offset), cbForReadAsync, priority);
    return 1;
}

// 0x80021CC4
// Name from the official library, identified by use; not in the PS2 symbols.
static void cbForReadAsync(s32 result, DvdCommand* command) {
    DvdFile* file = (DvdFile*)command;
    if (file->callback)
        file->callback(result, file);
}
}

// Texts of a function that the original linker removed. Nothing reads them, and a port can drop them.
extern "C" {
char lbl_802A0A44[] = "DVDRead(): specified area is out of the file  ";
char lbl_802A0A74[] = "DVDSeek(): offset is out of the file  ";
char lbl_802A0A9C[] = "Warning: DVDOpenDir(): file '%s' was not found under %s.\n";
char lbl_802A0AD8[] = "DVDPrepareStreamAsync(): Specified start address (filestart(0x%x) + offset(0x%x)) is not 32KB aligned";
char lbl_802A0B40[] = "DVDPrepareStreamAsync(): Specified length (0x%x) is not a multiple of 32768(32*1024)";
char lbl_802A0B98[] = "DVDPrepareStreamAsync(): The area specified (offset(0x%x), length(0x%x)) is out of the file";
char lbl_802A0BF4[] = "DVDPrepareStream(): Specified start address (filestart(0x%x) + offset(0x%x)) is not 32KB aligned";
char lbl_802A0C58[] = "DVDPrepareStream(): Specified length (0x%x) is not a multiple of 32768(32*1024)";
char lbl_802A0CA8[] = "DVDPrepareStream(): The area specified (offset(0x%x), length(0x%x)) is out of the file";
}
