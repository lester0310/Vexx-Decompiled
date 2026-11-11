
class CTextIterator {
public:
    void Initialize();
};

void CTextIterator::Initialize() {
    *(int*)((char*)this + 0x268) = 0;
    *(int*)((char*)this + 0x274) = 0;
    *(int*)((char*)this + 0x278) = 0;
    *(int*)((char*)this + 0x28c) = 0;
}
