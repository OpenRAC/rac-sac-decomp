/* FireProjectile__17Amoeboid_SpewBabyPC4VEC3P4VEC3 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spews a small amoeboid from a fixed offset on this one towards the target
 * position kept in the state. The new moby that the spew returns is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct Navigate {
    char pad_00[0x44];
} Navigate;

typedef struct AmoeboidParams {
    Navigate navigate;              /* 0x00 */
    unsigned int maxBabies;         /* 0x44 */
    Moby *unk_48;                   /* 0x48 */
    Moby *controller;               /* 0x4C */
    unsigned char unk_50;           /* 0x50 */
    unsigned char unk_51;           /* 0x51 */
    char pad_52[2];
    Moby *unk_54;                   /* 0x54 */
} AmoeboidParams;

struct Moby {
    char pad_00[0x54];
    AmoeboidParams *params;         /* 0x54 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Amoeboid_SpewBaby {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x10];
    VEC3 targetPos;                 /* 0x18 */
} Amoeboid_SpewBaby;

extern const VEC3 D_L16_002B7060;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *m, const VEC3 *v);
extern Moby *AmoeboidSmall_Spew__FP4MobyPC4VEC3T1P8NavigateT0N20bT7Ui(Moby *parent, const VEC3 *from, const VEC3 *to,
    Navigate *navigate, Moby *a4, Moby *a5, Moby *a6, int a7, int a8, unsigned int a9);

void FireProjectile__17Amoeboid_SpewBabyPC4VEC3P4VEC3(Amoeboid_SpewBaby *self, const VEC3 *from, VEC3 *velocity)
{
    Moby *moby = self->machine->moby;
    AmoeboidParams *params = moby->params;
    VEC3 pos;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, moby, &D_L16_002B7060);
    AmoeboidSmall_Spew__FP4MobyPC4VEC3T1P8NavigateT0N20bT7Ui(moby, &pos, &self->targetPos, &params->navigate,
        params->controller, params->unk_48, params->unk_54, params->unk_50 != 0, params->unk_51 != 0, params->maxBabies);
}
