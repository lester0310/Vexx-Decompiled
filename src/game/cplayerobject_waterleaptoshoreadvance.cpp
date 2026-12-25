extern "C" {
void Fall__13CPlayerObjectFi(void*, int);
}

class CPlayerObject {
public:
    char pad[0xa34];
    int m_field_a34;

    void WaterLeapToShoreAdvance();
};

void CPlayerObject::WaterLeapToShoreAdvance() {
    if (m_field_a34 != 0) {
        Fall__13CPlayerObjectFi(this, 1);
    }
}
