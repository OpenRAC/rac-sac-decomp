/* PiggyNormal_Spawn__FP4Moby10DamageInfoff -- 1232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a pig in the place of an enemy, or a free one without an enemy. The pig gets an
 * upright matrix and is enlarged unless the enemy has one of four models. Its timer is a
 * fixed time, or a random one that grows with the share of the enemy's health the damage takes.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

/* One behaviour of the pig; every kind of state derives from it. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
    int unk_0C;                     /* 0x0C */
} State;

typedef struct StateMachine {
    char pad_00[0x8C];
} StateMachine;

typedef struct ArenaIdle {
    State base;                     /* 0x00 */
    const void *config;             /* 0x10 */
} ArenaIdle;

typedef struct ArenaPlayAnim {
    State base;                     /* 0x00 */
    const void *config;             /* 0x10 */
} ArenaPlayAnim;

typedef struct EffectCallbackManager {
    void *head;                     /* 0x00 */
} EffectCallbackManager;

typedef struct PiggyNormalContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    char navCollision[0x44];        /* 0x020 */
    struct Moby *parent;            /* 0x064 */
    int unk_68;                     /* 0x068 */
    int noSparkles;                 /* 0x06C */
    unsigned char disguise;         /* 0x070 */
    unsigned char changedModel;     /* 0x071 */
    unsigned char enlarged;         /* 0x072 */
    unsigned char unk_73;           /* 0x073 */
    StateMachine machine;           /* 0x074 */
    ArenaIdle idle;                 /* 0x100 */
    ArenaPlayAnim playAnim;         /* 0x114 */
    ArenaPlayAnim enter;            /* 0x128 */
    ArenaPlayAnim leave;            /* 0x13C */
    State explode;                  /* 0x150 */
    State revert;                   /* 0x160 */
    State chase;                    /* 0x170 */
    State wander;                   /* 0x180 */
    EffectCallbackManager effects;  /* 0x190 */
    char transientData[4];          /* 0x194 */
} PiggyNormalContent;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int modelHash;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct MobyInterface;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[8];
    const struct MobyInterface *methods;    /* 0x10 */
    char pad_14[0x37];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    PiggyNormalContent *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    unsigned int unk_68;            /* 0x68 */
    char pad_6C[4];
    float timer;                    /* 0x70 */
    char pad_74[4];
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int unk_7A : 4;        /* 0x7A */
    unsigned int unk_7A_4 : 12;
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    int unk_5C;                     /* 0x5C */
} GadgetData;

extern float sqrtf(float x);
extern int rand(void);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int form, const void *matrix, unsigned char flag);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int visible);
extern void NavCollision_Setup__FP12NavCollisionPC7MATRIX4b(void *collision, const void *matrix, int flag);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    inverse = 1.0f / sqrtf(square);
    v->x = v->x * inverse;
    v->y = v->y * inverse;
    v->z = v->z * inverse;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float RandomRange(float base, float range)
{
    return (float)rand() * 4.65661287e-10f * range + base;
}

static __inline__ float Max(float a, float b)
{
    return a < b ? b : a;
}

Moby *PiggyNormal_Spawn__FP4Moby10DamageInfoff(Moby *parent, int info, float health, float damage)
{
    unsigned int form;
    Moby *moby;

    if (GADGET_IsModInstalled__FUiUi(8, 0x13) && info == 3) {
        form = 0xAAE89409;
    } else {
        form = 0x3ECF473D;
    }
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x3ECF473D, form, parent, 0);
    if (moby != 0) {
        PiggyNormalContent *content = moby->state;
        GadgetData *gadget = GADGET_GetData__FUi(8);

        Normalize(&moby->forward);
        Cross(&moby->right, &moby->up, &moby->forward);
        moby->right.w = 0.0f;
        Normalize(&moby->right);
        Cross(&moby->up, &moby->forward, &moby->right);
        moby->up.w = 0.0f;
        NavCollision_Setup__FP12NavCollisionPC7MATRIX4b(content->navCollision, moby, 0);

        if (parent != 0 && parent->type != 0) {
            unsigned int model = parent->type->forms[parent->form].modelHash;

            if (model == 0xF1B2B8B2 || model == 0xAD8D6FFB || model == 0x425942AE || model == 0xDBEBA95A) {
                content->enlarged = 0;
            } else {
                Scale(&moby->right, 1.5f);
                Scale(&moby->up, 1.5f);
                Scale(&moby->forward, 1.5f);
                content->enlarged = 1;
            }
        }
        content->noSparkles = gadget->unk_5C;
        content->unk_68 = 0;
        if (info == 3) {
            moby->timer = 8.0f;
            content->disguise = 0;
            content->parent = 0;
            if (form == 0x3ECF473D) {
                MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 1, 0);
                content->changedModel = 0;
            } else {
                content->changedModel = 1;
            }
        } else {
            float ratio = damage / health;
            float min = RandomRange(1.0f, 3.0f);
            float max = Max(RandomRange(3.0f, 5.0f), min + 1.0f);

            moby->timer = (max - min) * ratio + min;
            content->parent = parent;
            content->changedModel = 0;
            content->disguise = 1;
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 0, 0);
        }
    }
    return moby;
}
