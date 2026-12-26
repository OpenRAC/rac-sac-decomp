/* Finished__14Amoeboid_Death -- 780 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Buds up to two small amoeboids around the dying one while the controller has
 * room for them, then shrinks the body to almost nothing and explodes it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby Moby;

typedef struct Navigate {
    char pad_00[0x44];
    unsigned int maxEnemies;        /* 0x44 */
    Moby *field_48;                 /* 0x48 */
    Moby *controller;               /* 0x4C */
    unsigned char field_50;         /* 0x50 */
    unsigned char field_51;         /* 0x51 */
    char pad_52[2];
    Moby *field_54;                 /* 0x54 */
} Navigate;

/* One enemy the controller keeps track of. */
typedef struct EnemySlot {
    int moby;                       /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *nav;                  /* 0x54 */
    EnemySlot *vars;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Amoeboid_Death {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} Amoeboid_Death;

extern const VEC3 D_L16_002B7060;

extern int rand(void);
extern Moby *AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(Moby *parent, const VEC3 *from, const VEC3 *to, Navigate *nav, Moby *controller, Moby *b, Moby *c, int flag1, int flag2, unsigned int max, int flag3);
extern void AmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void Amoeboid_Explode__FP4Moby(Moby *moby);

/* Tells whether the controller can take another enemy besides the pending ones. */
static __inline__ int HasRoom(Moby *controller, unsigned int max, int pending)
{
    unsigned int count = 0;
    unsigned int i;
    EnemySlot *slots = controller->vars;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby != 0) {
            count++;
        }
    }
    return count < max - pending;
}

static __inline__ float RandRange(float min, float max)
{
    return min + (max - min) * (rand() * 4.65661287e-10f);
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Scale(VEC4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

int Finished__14Amoeboid_Death(Amoeboid_Death *self)
{
    Moby *moby = self->machine->moby;
    Navigate *nav = moby->nav;
    Moby *last = moby;
    int i;

    moby->flags |= 8;
    for (i = 0; i < 2; i++) {
        if (HasRoom(nav->controller, nav->maxEnemies, i)) {
            VEC3 from;
            VEC3 to;
            VEC3 offset;

            Set(&offset, RandRange(-0.25f, 0.25f), 0.0f, RandRange(-0.25f, 0.25f));
            Copy(&from, (VEC3 *)&last->pos);
            Add(&from, &offset);
            Add(&from, &D_L16_002B7060);
            Copy(&to, &from);
            Add(&to, &offset);
            Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, (VEC4 *)&from, 0, 0);
            last = AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(moby, &from, &to, nav, nav->controller, nav->field_48, nav->field_54, nav->field_50 != 0, nav->field_51 != 0, nav->maxEnemies, 0);
            if (last != 0) {
                AmoeboidSmall_AddController__FP4Moby(last);
            }
        }
    }
    Scale(&moby->right, 0.0001f);
    Scale(&moby->up, 0.0001f);
    Scale(&moby->fwd, 0.0001f);
    Amoeboid_Explode__FP4Moby(moby);
    return 0;
}
