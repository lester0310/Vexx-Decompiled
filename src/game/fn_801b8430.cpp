extern "C" {
extern void* lbl_802C06E8;
extern void* lbl_802BDA08;

extern const float lbl_802828B8; // -0.349066f
extern const float lbl_802828BC; // -1.0472f
extern const float lbl_802828C0; // 0.0f
extern const float lbl_802828C4; // 0.349066f
extern const float lbl_802828C8; // 1.0472f
extern const float lbl_802828CC; // 7.0f
extern const float lbl_802828D0; // 2.0f
extern const float lbl_802828D4; // -1.0f
extern const float lbl_802828D8; // 10.0f
extern const float lbl_802828DC; // 5.0f
extern const float lbl_802828E0; // 2.25f
extern const float lbl_802828E4; // 1.5f
extern const float lbl_802828E8; // 1.25f
extern const float lbl_802828EC; // 1.0f
extern const float lbl_802828F0; // 3.83972f
extern const float lbl_802828F4; // 3.49066f
extern const float lbl_802828F8; // 3.14159f
extern const float lbl_802828FC; // 2.79253f
extern const float lbl_80282900; // 2.44346f
extern const float lbl_80282904; // 1.75f
extern const float lbl_80282908; // 2.5f
extern const float lbl_8028290C; // 4.0f
extern const float lbl_80282910; // 0.75f
extern const float lbl_80282914; // 6.0f
extern const float lbl_80282918; // 3.0f
extern const float lbl_8028291C; // 12.0f
extern const float lbl_80282920; // 16.0f
extern const float lbl_80282924; // 18.0f

void fn_801CF80C(void* self);
void fn_80254C58(void* self);
void fn_8023F044(void* self, int arg);
void fn_80254DE8(void* out, const float* a, const float* b);

struct Pair {
    float x;
    float y;
};

void* fn_801B8430(char* self) {
    fn_801CF80C(self);

    *(void**)(self + 608) = &lbl_802C06E8;

    Pair r1_8;
    Pair r1_24;

    Pair in_table[10];
    Pair out_table[10];

    for (int i = 0; i < 6; ++i) {
    }

    r1_8.x = lbl_802828B8;
    r1_8.y = lbl_802828BC;
    r1_24.x = lbl_802828C4;
    r1_24.y = lbl_802828C8;

    *(unsigned char*)(self + 947) = 1;
    *(void**)(self + 608) = &lbl_802BDA08;

    *(Pair*)(self + 1552) = r1_8;
    *(float*)(self + 1552 + 8) = lbl_802828C0;

    *(Pair*)(self + 1564) = r1_24;
    *(float*)(self + 1564 + 8) = lbl_802828C0;

    *(int*)(self + 1480) = 0;
    *(unsigned char*)(self + 943) = 0;

    *(float*)(self + 1576) = lbl_802828C0;
    *(float*)(self + 1576 + 4) = lbl_802828C0;
    *(float*)(self + 1576 + 8) = lbl_802828C0;

    *(float*)(self + 1588) = lbl_802828C0;
    *(float*)(self + 1588 + 4) = lbl_802828C0;
    *(float*)(self + 1588 + 8) = lbl_802828C0;

    *(float*)(self + 1600) = lbl_802828CC;
    *(float*)(self + 1600 + 4) = lbl_802828D0;
    *(float*)(self + 1600 + 8) = lbl_802828D4;
    *(float*)(self + 1600 + 12) = lbl_802828D4;
    fn_80254C58(self + 1600);

    *(float*)(self + 1616) = lbl_802828D4;
    *(float*)(self + 1616 + 4) = lbl_802828D4;
    *(float*)(self + 1616 + 8) = lbl_802828D4;
    *(float*)(self + 1616 + 12) = lbl_802828D4;

    *(float*)(self + 1632) = lbl_802828D8;
    *(float*)(self + 1632 + 4) = lbl_802828DC;
    *(float*)(self + 1632 + 8) = lbl_802828D4;
    *(float*)(self + 1632 + 12) = lbl_802828D4;
    fn_80254C58(self + 1632);

    *(float*)(self + 1648) = lbl_802828D4;
    *(float*)(self + 1648 + 4) = lbl_802828D4;
    *(float*)(self + 1648 + 8) = lbl_802828D4;
    *(float*)(self + 1648 + 12) = lbl_802828D4;

    fn_8023F044(self + 1664, 0);

    *(float*)(self + 1664 + 12) = lbl_802828D4;
    *(float*)(self + 1680) = lbl_802828C0;
    *(int*)(self + 1684) = -1;
    *(float*)(self + 1688) = lbl_802828D4;
    *(int*)(self + 1692) = -1;
    *(int*)(self + 1696) = 0;
    *(int*)(self + 1700) = -1;
    *(int*)(self + 1704) = 0;

    for (int i = 0; i < 5; ++i) {
        *(float*)(self + 1788 + i * 8) = lbl_802828C0;
        *(float*)(self + 1788 + i * 8 + 4) = lbl_802828C0;
    }

    for (int i = 0; i < 5; ++i) {
        *(float*)(self + 1828 + i * 8) = lbl_802828C0;
        *(float*)(self + 1828 + i * 8 + 4) = lbl_802828C0;
    }

    *(float*)(self + 1868) = lbl_802828C0;
    *(float*)(self + 1868 + 4) = lbl_802828C0;
    *(float*)(self + 1868 + 8) = lbl_802828C0;

    *(unsigned char*)(self + 1883) = 0;
    *(float*)(self + 1192) = lbl_802828D4;
    *(float*)(self + 1720) = lbl_802828E8;
    *(float*)(self + 1728) = lbl_802828F0;
    *(float*)(self + 1732) = lbl_802828F4;
    *(float*)(self + 1736) = lbl_802828F8;
    *(float*)(self + 1740) = lbl_802828FC;

    *(unsigned char*)(self + 1880) = 0;
    *(unsigned char*)(self + 1881) = 0;
    *(unsigned char*)(self + 1882) = 0;

    *(float*)(self + 1708) = lbl_802828E0;
    *(float*)(self + 1716) = lbl_802828E4;
    *(float*)(self + 1748) = lbl_802828E4;
    *(unsigned char*)(self + 944) = 1;
    *(float*)(self + 1744) = lbl_80282900;
    *(float*)(self + 1724) = lbl_802828EC;
    *(float*)(self + 1712) = lbl_802828D0;
    *(float*)(self + 1752) = lbl_80282904;

    *(float*)(self + 1756) = lbl_802828E0;
    *(float*)(self + 1768) = lbl_80282910;
    *(float*)(self + 1776) = lbl_802828E4;
    *(float*)(self + 1780) = lbl_80282904;
    *(float*)(self + 1760) = lbl_80282908;
    *(float*)(self + 1764) = lbl_8028290C;
    *(float*)(self + 1772) = lbl_802828EC;
    *(float*)(self + 1784) = lbl_80282914;

    in_table[0].x = lbl_80282918;
    in_table[0].y = lbl_802828EC;
    fn_80254DE8(&out_table[0], (const float*)&in_table[0], (const float*)&in_table[0] + 1);
    *(Pair*)(self + 1788) = out_table[0];

    in_table[1].x = lbl_8028290C;
    in_table[1].y = lbl_802828EC;
    fn_80254DE8(&out_table[1], (const float*)&in_table[1], (const float*)&in_table[1] + 1);
    *(Pair*)(self + 1796) = out_table[1];

    in_table[2].x = lbl_80282914;
    in_table[2].y = lbl_802828D0;
    fn_80254DE8(&out_table[2], (const float*)&in_table[2], (const float*)&in_table[2] + 1);
    *(Pair*)(self + 1804) = out_table[2];

    in_table[3].x = lbl_802828CC;
    in_table[3].y = lbl_802828D0;
    fn_80254DE8(&out_table[3], (const float*)&in_table[3], (const float*)&in_table[3] + 1);
    *(Pair*)(self + 1812) = out_table[3];

    in_table[4].x = lbl_802828D8;
    in_table[4].y = lbl_802828D0;
    fn_80254DE8(&out_table[4], (const float*)&in_table[4], (const float*)&in_table[4] + 1);
    *(Pair*)(self + 1820) = out_table[4];

    in_table[5].x = lbl_802828CC;
    in_table[5].y = lbl_80282918;
    fn_80254DE8(&out_table[5], (const float*)&in_table[5], (const float*)&in_table[5] + 1);
    *(Pair*)(self + 1828) = out_table[5];

    in_table[6].x = lbl_802828D8;
    in_table[6].y = lbl_80282918;
    fn_80254DE8(&out_table[6], (const float*)&in_table[6], (const float*)&in_table[6] + 1);
    *(Pair*)(self + 1836) = out_table[6];

    in_table[7].x = lbl_8028291C;
    in_table[7].y = lbl_80282918;
    fn_80254DE8(&out_table[7], (const float*)&in_table[7], (const float*)&in_table[7] + 1);
    *(Pair*)(self + 1844) = out_table[7];

    in_table[8].x = lbl_80282920;
    in_table[8].y = lbl_80282918;
    fn_80254DE8(&out_table[8], (const float*)&in_table[8], (const float*)&in_table[8] + 1);
    *(Pair*)(self + 1852) = out_table[8];

    in_table[9].x = lbl_80282924;
    in_table[9].y = lbl_802828DC;
    fn_80254DE8(&out_table[9], (const float*)&in_table[9], (const float*)&in_table[9] + 1);
    *(Pair*)(self + 1860) = out_table[9];

    return self;
}
}
