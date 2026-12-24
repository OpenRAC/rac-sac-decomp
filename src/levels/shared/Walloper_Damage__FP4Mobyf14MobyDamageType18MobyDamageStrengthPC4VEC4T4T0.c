/* Walloper_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the content of an attacking object which way the Walloper stands, so
 * that the attacker is pushed; no other damage is taken.
 *
 * The height of the direction is computed and stored and then replaced by zero before it is
 * read, as in the original code.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 VEC4;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C, bit 15: the state is a content object */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *klass;               /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
} Moby;

typedef struct MobyContent {
    char pad_00[4];
    const struct ContentVTable *vtable; /* 0x04 */
} MobyContent;

typedef struct ContentVTable {
    char pad_00[8];
    short pushDelta;                /* 0x08 */
    short pad_0A;
    int (*push)(void *self, Moby *moby, const VEC3 *direction, int a, int b); /* 0x0C */
} ContentVTable;

extern float sqrtf(float x);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

/* Returns whether the vector was long enough to be normalized. */
static __inline__ unsigned char Normalize(VEC3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length2 < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(length2);
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

static __inline__ MobyContent *GetContent(Moby *moby)
{
    if (moby->type->klass->flags & 0x8000)
        return moby->state;
    return 0;
}

int Walloper_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    MobyContent *content = GetContent(source);

    if (content != 0) {
        VEC3 direction;

        Sub(&direction, &self->pos, &source->pos);
        direction.y = 0.0f;
        if (!Normalize(&direction))
            Negate(&direction, &source->forward);
        content->vtable->push((char *)content + content->vtable->pushDelta, source, &direction, 0, 0);
        return 5;
    }
    return 0;
}
