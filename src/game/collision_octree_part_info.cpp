#include "game/Q_Collision.hpp"

class CProperty;

extern "C" {
extern const CProperty MemberProperties__Q214CCollisionPart9CPartInfo[];
extern const char lbl_8026E1F8[];
extern const char lbl_8026E200[];
extern const char lbl_8026E208[];
int GetProperty__15CTextFileParserFPvPC9CProperty(void* pParser, void* pTarget, const CProperty* pProps);
}

class CTextFileParser
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual const char* GetValue();               // +0x50
    virtual int IsKey(const char* name);          // +0x58
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual int ReadInt(const char* name, int* out); // +0x170
};

class CCollisionPart
{
public:
    enum KindType
    {
        KIND_NONE = 0,
        KIND_SPHERE = 1,
        KIND_BOX = 2,
        KIND_CYLINDER = 3,
        KIND_OCTREE = 4
    };

    struct CPartInfo
    {
        vector3 m_Position;      // 0x00
        vector3 m_Size;          // 0x0C
        s16     m_PartIndex;     // 0x18
        s16     m_MaterialIndex; // 0x1A
        u8      m_Kind;          // 0x1C
        u8      m_Flags;         // 0x1D
        void*   m_Extra;         // 0x20
        void*   m_Name;          // 0x24
    };
};

/**
 * @brief CCollisionPart::CPartInfo::ParseProperty (0x8012223C, 528 B)
 *
 * Deserializes collision properties (flags, bone/part index, shape type)
 * from script files.
 */
extern "C" bool ParseProperty__Q214CCollisionPart9CPartInfoFR15CTextFileParser(
    CCollisionPart::CPartInfo* self, CTextFileParser& parser)
{
    bool handled = false;
    int value = 0;

    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, self, MemberProperties__Q214CCollisionPart9CPartInfo) != 0)
    {
        handled = true;
    }
    else if (parser.ReadInt(lbl_8026E1F8, &value) != 0)
    {
        self->m_Flags = (u8)value;
        if ((self->m_Flags & 0x7B) == 0)
        {
            self->m_Flags |= 0x78;
        }
        if ((self->m_Flags & 0x01) != 0)
        {
            self->m_Flags = (self->m_Flags | 0x78) & ~0x08;
        }
        if ((self->m_Flags & 0x02) != 0)
        {
            self->m_Flags = (self->m_Flags & ~0x78) | 0x08;
        }
    }
    else if (parser.ReadInt(lbl_8026E200, &value) != 0)
    {
        self->m_PartIndex = (s16)value;
    }
    else if (parser.IsKey(lbl_8026E208) != 0)
    {
        if (parser.GetValue()[0] != '\0' && parser.GetValue()[1] == '\0')
        {
            handled = true;
            switch (parser.GetValue()[0])
            {
            case 'S':
            case 's':
                self->m_Kind = CCollisionPart::KIND_SPHERE;
                break;
            case 'C':
            case 'c':
                self->m_Kind = CCollisionPart::KIND_CYLINDER;
                break;
            case 'B':
            case 'b':
                self->m_Kind = CCollisionPart::KIND_BOX;
                break;
            default:
                handled = false;
                break;
            }
        }
    }
    return handled;
}
