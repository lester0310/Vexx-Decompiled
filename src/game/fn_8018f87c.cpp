// 0x8018F87C - 0x80193190: buffered line-segment vertex initialization.
// Partial recovery. The NonMatching slice supplies the retail implementation.
struct BufferedLineRecord
{
    unsigned int index;
    float value0;
    float value1;
    float value2;
    void *buffer;
};

extern "C" {
extern unsigned int lbl_8031D144;
extern unsigned char lbl_8031D148[];
extern unsigned char lbl_8031D470[];
extern unsigned char lbl_8031E4B0[];
extern float lbl_802A7A40;
extern float lbl_8027CC0C;
void fn_8012595C(void *buffer);
void fn_80125990(void *buffer, unsigned int flags);

void fn_8018F87C(int initialize, unsigned int mode)
{
    if (mode != 0xFFFF)
        return;

    if (initialize == 0)
    {
        fn_80125990(lbl_8031D148, 2);
        return;
    }

    lbl_8031D144 = 0;
    fn_8012595C(lbl_8031D148);

    BufferedLineRecord *records = (BufferedLineRecord *)lbl_8031D470;
    for (unsigned int index = 1; index <= 5; ++index)
    {
        records[index - 1].index = index;
        records[index - 1].value0 = lbl_802A7A40;
        records[index - 1].value1 = lbl_8027CC0C;
        records[index - 1].value2 = 0.0f;
        records[index - 1].buffer = lbl_8031E4B0;
    }

    records[5].index = 0x24;
    records[5].value0 = lbl_802A7A40;
    records[5].value1 = lbl_8027CC0C;
    records[5].value2 = lbl_8027CC0C;
    records[5].buffer = lbl_8031E4B0 + 0x1FC;

    // The remaining records and later initialization blocks are unrecovered.
}
}
