// MATCHING: 72/72 instructions.
// - Each arm stores its own result: sched2 cannot hoist the 0x79C store past the
//   cond load, and the final (post-sched2) cross-jump pass merges the identical
//   tail stores into the join, giving retail's stfs-before-lwz order.
// - Block-local hoisted `&lbl_80280F68` keeps the scale address as one lis
//   (lo_sum per arm) and the multiplies inside the arms (no shared tail).
// - The cond test is dead: both arms run the same code, so the post-sched2 jump
//   pass deletes the branch and leaves retail's lone `cmpwi r9,0`.
extern "C" {
extern float lbl_80280F64;
extern float lbl_80280F68;
extern float lbl_80280F6C;
extern float lbl_80280F70;

void* fn_801ACA04(void*);

void fn_801AB980(char* self) {
    {
        const float* pk = &lbl_80280F68;
        float v = *(float*)(self + 0x798);
        float d = lbl_80280F64;
        if (v > d) {
            *(float*)(self + 0x798) = (v - d) * *pk;
        } else if (v < lbl_80280F6C) {
            *(float*)(self + 0x798) = (v + d) * *pk;
        } else {
            *(float*)(self + 0x798) = lbl_80280F70;
        }
    }
    {
        const float* pk = &lbl_80280F68;
        float v = *(float*)(self + 0x79C);
        float d = lbl_80280F64;
        if (v > d) {
            *(float*)(self + 0x79C) = (v - d) * *pk;
        } else if (v < lbl_80280F6C) {
            *(float*)(self + 0x79C) = (v + d) * *pk;
        } else {
            *(float*)(self + 0x79C) = lbl_80280F70;
        }
    }

    int cond = 0;
    if (*(int*)(self + 0x6B8) <= 0 || (*(int*)(self + 0x5C4) & 0x20) != 0) {
        cond = 1;
    }

    if (cond != 0) {
        if (fn_801ACA04(self) != 0) {
            *(float*)((char*)fn_801ACA04(self) + 0x2EC) = *(float*)(self + 0x798);
            *(float*)((char*)fn_801ACA04(self) + 0x2F0) = *(float*)(self + 0x79C);
        }
    } else {
        if (fn_801ACA04(self) != 0) {
            *(float*)((char*)fn_801ACA04(self) + 0x2EC) = *(float*)(self + 0x798);
            *(float*)((char*)fn_801ACA04(self) + 0x2F0) = *(float*)(self + 0x79C);
        }
    }
}
}
