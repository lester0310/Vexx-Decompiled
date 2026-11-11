extern "C" {
void SetRendered__6CActorFi(void*, int);
void Setup__6CActorFv(void*);
void fn_801A0998(void*);
}

class CTextIterator {
public:
    void Setup();
};

void CTextIterator::Setup() {
    SetRendered__6CActorFi(this, 0);
    Setup__6CActorFv(this);
    fn_801A0998(this);
}
