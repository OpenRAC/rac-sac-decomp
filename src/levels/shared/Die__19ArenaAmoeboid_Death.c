/* Die__19ArenaAmoeboid_Death -- 1128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the amoeboid: gives back its attack slot, splits it into smaller ones while the
 * controller has room, lets the player comment on the end of a large one, which also
 * drops the crown, then shrinks the body, splashes goo and removes it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Navigate Navigate;
typedef struct GooSplashConfig GooSplashConfig;
typedef struct Moby Moby;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];           /* 0x000 */
    char pad_180[0x14];
    unsigned char numActive;        /* 0x194 */
} ControllerData;

typedef struct ArenaAmoeboidData {
    char pad_00[0x20];
    Moby *controller;               /* 0x20 */
    char pad_24[0x1C];
    unsigned int slot;              /* 0x40 */
    char pad_44[0x5C];
    int size;                       /* 0xA0 */
} ArenaAmoeboidData;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    void *data;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaAmoeboid_Death {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ArenaAmoeboid_Death;

extern const VEC3 D_L03_002D4408[];
extern const char D_L03_002CFD70[];     /* "ht_ratchet_yes" */
extern const char D_L03_002CFD80[];     /* "ht_ratchet_yeah" */
extern const VEC3 D_L03_002CFD90;
extern const GooSplashConfig D_L03_002D4520;

extern int rand(void);
extern void *memset(void *dst, int value, unsigned int size);
extern void EnemyController_StopRanged__FP4MobyUi(Moby *controller, unsigned int slot);
extern Moby *ArenaAmoeboidMedium_Bud__FP4MobyP8NavigateT0b(Moby *parent, Navigate *navigate, Moby *controller, int flag);
extern Moby *ArenaAmoeboidLarge_Bud__FP4MobyP8NavigateT0(Moby *parent, Navigate *navigate, Moby *controller);
extern Moby *ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0(Moby *parent, const VEC3 *pos, const VEC3 *target, Navigate *navigate, Moby *controller);
extern void ArenaAmoeboidLM_AddController__FP4Moby(Moby *moby);
extern void ArenaAmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void Arena4Trash_SpawnCrown__FPC7MATRIX4PC4VEC3(const MATRIX4 *matrix, const VEC3 *offset);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(MATRIX4 *matrix, const GooSplashConfig *config);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xF, 0, 0); \
    } while (0)

static __inline__ int TestBit(int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ int IsAttacking(Moby *controller, unsigned int slot)
{
    return TestBit(((ControllerData *)controller->data)->slots[slot].flags, 5);
}

/* Frees an attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(Moby *controller, unsigned int slot)
{
    if (slot != 0xFF) {
        ControllerData *data = controller->data;
        AttackSlot *entry = &data->slots[slot];

        if (entry->flags & 1) {
            data->numActive--;
        }
        memset(entry, 0, sizeof(AttackSlot));
    }
}

static __inline__ int CountUsedSlots(Moby *controller)
{
    ControllerData *data = controller->data;
    int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (data->slots[i].moby != 0) {
            count++;
        }
    }
    return count;
}

static __inline__ float RandomRange(float low, float high)
{
    return low + (high - low) * (rand() * (1.0f / 2147483648.0f));
}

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

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void Die__19ArenaAmoeboid_Death(ArenaAmoeboid_Death *self)
{
    Moby *moby = self->machine->moby;
    ArenaAmoeboidData *data = moby->data;
    Navigate *navigate = moby->navigate;
    int count;
    int i;

    if (IsAttacking(data->controller, data->slot)) {
        EnemyController_StopRanged__FP4MobyUi(data->controller, data->slot);
    }
    ReleaseSlot(data->controller, data->slot);
    moby->flags |= 8;

    count = data->size == 2 ? 4 : 2;
    for (i = 0; i < count; i++) {
        int used = CountUsedSlots(data->controller);

        /* The first bud may still be made when all slots are used. */
        if (!((i != 0 && used < 12) || (i == 0 && used < 13))) {
            continue;
        }
        if (data->size == 1) {
            Moby *bud = ArenaAmoeboidMedium_Bud__FP4MobyP8NavigateT0b(moby, navigate, data->controller, 0);

            if (bud != 0) {
                ArenaAmoeboidLM_AddController__FP4Moby(bud);
            }
        } else if (data->size == 0) {
            VEC3 pos;
            VEC3 target;
            VEC3 offset;
            Moby *bud;

            Set(&offset, RandomRange(-0.25f, 0.25f), 0.0f, RandomRange(-0.25f, 0.25f));
            Copy(&pos, (const VEC3 *)&moby->matrix.pos);
            Add(&pos, &pos, &offset);
            Add(&pos, &pos, &D_L03_002D4408[data->size]);
            Add(&target, &pos, &offset);
            bud = ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0(moby, &pos, &target, navigate, data->controller);
            if (bud != 0) {
                ArenaAmoeboidSmall_AddController__FP4Moby(bud);
            }
        } else if (data->size == 2) {
            Moby *bud = ArenaAmoeboidLarge_Bud__FP4MobyP8NavigateT0(moby, navigate, data->controller);

            if (bud != 0) {
                ArenaAmoeboidLM_AddController__FP4Moby(bud);
            }
        }
    }

    if (data->size == 2) {
        if (rand() & 1) {
            SHOW_HELP(D_L03_002CFD70, -0xF8);
        } else {
            SHOW_HELP(D_L03_002CFD80, -0xF9);
        }
    }
    {
        VEC3 crownOffset = D_L03_002CFD90;

        if (data->size == 2) {
            Arena4Trash_SpawnCrown__FPC7MATRIX4PC4VEC3(&moby->matrix, &crownOffset);
        }
    }
    data->controller = 0;

    Scale((VEC3 *)&moby->matrix.right, 0.0001f);
    Scale((VEC3 *)&moby->matrix.up, 0.0001f);
    Scale((VEC3 *)&moby->matrix.forward, 0.0001f);
    moby->flags |= 0x10;
    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(&moby->matrix, &D_L03_002D4520);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
