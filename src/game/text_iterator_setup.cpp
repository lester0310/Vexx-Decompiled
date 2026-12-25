extern "C" {
void SetRendered__6CActorFi(void*, int);
void Setup__6CActorFv(void*);
void BuildTextIdList__13CTextIteratorFv(void*);
}

class CTextIterator {
public:
    void Setup();
};

void CTextIterator::Setup() {
    SetRendered__6CActorFi(this, 0);
    Setup__6CActorFv(this);
    BuildTextIdList__13CTextIteratorFv(this);
}
