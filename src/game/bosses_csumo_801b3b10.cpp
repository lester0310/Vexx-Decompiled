class CActor {};

template <class T>
class safe_ptr;

template <>
class safe_ptr<CActor> {
public:
    CActor* operator()() const;
};

extern "C" {
void fn_801D3550(void* dst, void* src);
}

namespace Bosses {

class CSumo {
public:
    void EnterReturnMode();

    char pad[0x53C];
    char m_field53c[0x558 - 0x53C];
    char m_field558[0x580 - 0x558];
    safe_ptr<CActor> m_actor; // 0x580
};

void CSumo::EnterReturnMode()
{
    fn_801D3550(m_field53c, (char*)m_actor() + 0x48);
    fn_801D3550(m_field558, (char*)m_actor() + 0x48);
}

}
