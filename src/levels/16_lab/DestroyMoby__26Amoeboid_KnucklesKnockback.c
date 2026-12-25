/* DestroyMoby__26Amoeboid_KnucklesKnockback -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bursts the amoeboid: throws off up to two small ones while its group has room
 * for them, the second from where the first one was, shrinks the body to almost
 * nothing and lets it explode.
 * The start position is read from the last small one even when none was made.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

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

/* One small amoeboid owned by the group controller. */
typedef struct BabySlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} BabySlot;

struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    AmoeboidParams *params;         /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Amoeboid_KnucklesKnockback {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Amoeboid_KnucklesKnockback;

extern const VEC3 D_L16_002B7060;

extern int rand(void);
extern Moby *AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(Moby *parent, const VEC3 *from, const VEC3 *to,
    Navigate *navigate, Moby *a4, Moby *a5, Moby *a6, int a7, int a8, unsigned int a9, int a10);
extern void AmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern void Amoeboid_Explode__FP4Moby(Moby *moby);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

static __inline__ unsigned int CountBabies(Moby *controller)
{
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (((BabySlot *)controller->state)[i].moby != 0) {
            count++;
        }
    }
    return count;
}

void DestroyMoby__26Amoeboid_KnucklesKnockback(Amoeboid_KnucklesKnockback *self)
{
    Moby *moby = self->machine->moby;
    AmoeboidParams *params = moby->params;
    Moby *baby = moby;
    int i;

    moby->flags |= 8;
    for (i = 0; i < 2; i++) {
        if (CountBabies(params->controller) < params->maxBabies - i) {
            VEC3 from;
            VEC3 to;
            VEC3 offset;

            Set(&offset, RandomRange(-0.25f, 0.25f), 0.0f, RandomRange(-0.25f, 0.25f));
            Copy(&from, (const VEC3 *)&baby->pos);
            AddTo(&from, &offset);
            AddTo(&from, &D_L16_002B7060);
            Copy(&to, &from);
            AddTo(&to, &offset);
            baby = AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(moby, &from, &to, &params->navigate,
                params->controller, params->unk_48, params->unk_54, params->unk_50 != 0, params->unk_51 != 0,
                params->maxBabies, 0);
            if (baby != 0) {
                AmoeboidSmall_AddController__FP4Moby(baby);
            }
        }
    }
    Scale(&moby->row[0], 0.0001f);
    Scale(&moby->row[1], 0.0001f);
    Scale(&moby->row[2], 0.0001f);
    Amoeboid_Explode__FP4Moby(moby);
}
