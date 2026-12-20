/* GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FCE88.c (commit 3470a58cb).
 */

struct Slot {
    int f00;
    float f04;
    float f08;
    char f0C[0x58 - 0x0C];
};

struct Q {
    struct Slot slot[3];
    unsigned int f108;
    unsigned int f10C;
};

char *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(struct Q *a0, int a1, float a2)
{
    struct Slot *s;

    if (a0->f10C == 3) {
        a0->f108 = (a0->f108 + 1) % 3;
        a0->slot[a0->f108].f04 = 1.0f;
        a0->slot[a0->f108].f08 = 0.0f;
        a0->f10C = a0->f10C - 1;
    }
    s = &a0->slot[(a0->f108 + a0->f10C) % 3];
    s->f00 = a1;
    s->f08 = a2;
    s->f04 = 0.0f;
    a0->f10C = a0->f10C + 1;
    return s->f0C;
}
