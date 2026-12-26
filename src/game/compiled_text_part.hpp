#ifndef GAME_COMPILED_TEXT_PART_HPP
#define GAME_COMPILED_TEXT_PART_HPP
#pragma interface
// CCompiledTextPart: one entry of a compiled text file. Class, method and argument types are from the PS2 build; member names are descriptive.
// Include it after x_std::string.
struct vector2;
struct vector3;
struct vector4;
struct quaternion;

class CCompiledTextPart {
public:
    // INFERRED: the names
    enum Type {
        kNothing, kGroup, kNamedGroup, kEmpty, kBoolean, kInt8, kInt16, kInt32, kUInt8, kUInt16, kFloat, kText, kTexts
    };

    const void* m_start;           // 0: of the entry in the file; 0 for no entry
    int m_type;                    // 4: Type
    int m_size;                    // 8: of the values, in bytes
    const char* m_name;            // 12
    const char* m_text;            // 16: for kText and kNamedGroup
    const unsigned char* m_values; // 20: of a group: its first entry
    int m_length;                  // 24: of the whole entry
    int m_indentation;             // 28
    int m_count;                   // 32: of the values
    int unknown36;

    CCompiledTextPart();
    void Open(const void* start);
    const void* Next() const;
    // The entry after this one. For a group, the first one in it. INFERRED: the name
    const void* Following() const {
        if (m_type == kGroup || m_type == kNamedGroup)
            return m_values;
        return Next();
    }
    // Each gives 0 if the entry has no value of this kind.
    int Get(vector2& value, int index) const;
    int Get(vector3& value, int index) const;
    int Get(vector4& value, int index) const;
    int Get(quaternion& value, int index) const;
    int Get(double& value, int index) const;
    int Get(float& value, int index) const;
    int Get(int& value, int index) const;
    int Get(short& value, int index) const;
    int Get(signed char& value, int index) const;
    int Get(unsigned short& value, int index) const;
    int Get(unsigned char& value, int index) const;
    int Get(x_std::string& value) const;
    int GetNext(x_std::string& value, int& position) const;
    int GetBoolean(int& value) const;
    int GetInteger(int& value, int index) const;
};

#endif
