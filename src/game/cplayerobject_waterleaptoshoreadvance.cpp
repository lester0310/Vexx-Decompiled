extern "C" {
void fn_8017A820(void*, int);
}

class CPlayerObject {
public:
    char pad[0xa34];
    int m_field_a34;

    void WaterLeapToShoreAdvance();
};

void CPlayerObject::WaterLeapToShoreAdvance() {
    if (m_field_a34 != 0) {
        fn_8017A820(this, 1);
    }
}
