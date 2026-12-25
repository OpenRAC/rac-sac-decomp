/* SuckCannonManager_SuckMoby__FP4MobyT0b -- 956 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the suck cannon catch a moby.  A jack card is caught as it is; any other
 * moby takes the damage of the cannon and is replaced by a comet that keeps its
 * look.  The catch gets a random spin and joins the list of the manager.
 * Returns whether something was caught.  The last parameter is not used.  The
 * damage modes 0 and 1 are tested although they take the same plain value as any
 * unknown mode.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef int (*HitFn)(float damage, Moby *target, int a, int b, const VEC3 *pos, const VEC4 *dir, Moby *source);

typedef struct {
    char pad_00[0x20];
    unsigned int ammoType;      /* 0x20 */
    char pad_24[0x10];
} MobyForm;                     /* 0x34 */

typedef struct {
    char pad_00[0x4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x18];
    HitFn hit;                  /* 0x20 */
    char pad_24[0xC];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct {
    float scale;                /* 0x00 */
    VEC3 pos;                   /* 0x04 */
} SuckStart;

typedef struct {
    Moby *moby;                 /* 0x00 */
    SuckStart start;            /* 0x04 */
    float time;                 /* 0x14 */
    VEC3 axis;                  /* 0x18 */
    float spin;                 /* 0x24 */
    unsigned int bolts;         /* 0x28 */
} SuckedMoby;

typedef struct {
    void *player;               /* 0x000 */
    unsigned int count;         /* 0x004 */
    SuckedMoby sucked[6];       /* 0x008 */
} SuckCannonManager;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x3];
    void *sub;                  /* 0x48 */
    char pad_4C[0xC];
    SuckCannonManager *state;   /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;         /* 0x64 */
};

typedef struct {
    char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

typedef struct {
    int mode;                   /* 0x00 */
    float value;                /* 0x04 */
    int a;                      /* 0x08 */
    int b;                      /* 0x0C */
} DamageInfo;

extern PLAYER *g_pActivePlayer;
extern DamageInfo g_weaponstats_damageInfo[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char form);
extern void JackCard_Suck__FP4Moby(Moby *card);
extern unsigned int BoltController_CalcEnemySpew__FP4Moby(Moby *enemy);

static __inline__ int DamageMoby(Moby *target, int damageId, const VEC3 *pos, const VEC4 *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *p;
    float f;

    type = target->type;
    if (type->hit == 0)
        return -1;
    p = &g_weaponstats_damageInfo[damageId];
    switch (p->mode) {
    case 2:
        f = p->value * 0.5f;
        break;
    case 0:
    case 1:
    default:
        f = p->value;
        break;
    }
    return type->hit(f, target, p->a, p->b, pos, dir, source);
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* A random number between two limits. */
static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077392578125e-10f * range + low;
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float sine;
    float cosine;
    float radius;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.14159274f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

/* The type of the comet: the tie one, or the plain one for a moby with a sub-object. */
static __inline__ unsigned int CometType(int hasSub, unsigned int tie, unsigned int plain)
{
    return hasSub ? plain : tie;
}

int SuckCannonManager_SuckMoby__FP4MobyT0b(Moby *self, Moby *target, int force)
{
    SuckCannonManager *manager;
    Moby *caught;
    unsigned int bolts;

    if (target == 0) {
        return 0;
    }
    manager = self->state;
    bolts = 0;
    if (target->type->id == 0x9829C460) {
        caught = target;
        JackCard_Suck__FP4Moby(target);
    } else {
        unsigned int look = target->type->forms[target->form].ammoType;
        unsigned int comet = CometType(target->sub != 0, 0xF3AEA8BD, 0x7CC3E9BD);
        unsigned int result;                /* a miss, -1, counts as a large number */

        bolts = BoltController_CalcEnemySpew__FP4Moby(target);
        result = DamageMoby(target, 0xCF, 0, 0, g_pActivePlayer->moby);
        if (result < 2) {
            return 0;
        }
        caught = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(comet, look, &target->matrix, 0);
        if (caught == 0) {
            return 0;
        }
        target->flags |= 0x20000;
        caught->flags |= 0x20000;
        caught->flags |= 0x10;
    }
    manager->sucked[manager->count].moby = caught;
    manager->sucked[manager->count].time = 0.0f;
    manager->sucked[manager->count].bolts = bolts;
    manager->sucked[manager->count].spin = RandomRange(0.2f, 0.5f);
    manager->sucked[manager->count].start.scale = Length(&target->matrix.up);
    Copy3(&manager->sucked[manager->count].start.pos, &target->matrix.pos);
    RandomDirection(&manager->sucked[manager->count].axis);
    manager->count++;
    return 1;
}
