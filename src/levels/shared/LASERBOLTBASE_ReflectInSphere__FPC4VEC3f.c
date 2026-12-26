/* LASERBOLTBASE_ReflectInSphere__FPC4VEC3f -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends back every laser bolt that flies inside the sphere: the bolt starts again half a unit further out,
 * straight away from the center. A bolt that is practically in the center ends instead. Returns how many bolts
 * were sent back.
 *
 * Normalize copies a vector that is too short as it is. Here the result goes over the vector itself, so
 * that copy does nothing and the compiler removes it; the retail code shows it only in the registers and
 * the order round the test.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct ACTOR_Type {
    unsigned int actorOffset;               /* 0x00 */
    unsigned int actorSize;                 /* 0x04 */
} ACTOR_Type;

typedef struct LASERBOLTBASE_Config {
    char pad_00[4];
    float speed;                            /* 0x04 */
} LASERBOLTBASE_Config;

typedef struct LASERBOLTBASE_Actor {
    float time;                             /* 0x00 */
    char pad_04[0xC];
    VEC3 origin;                            /* 0x10 */
    VEC3 dir;                               /* 0x1C */
    char pad_28[0xC];
} LASERBOLTBASE_Actor;

/* A block of consecutive actors. */
typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    LASERBOLTBASE_Actor *actors;            /* 0x0C */
    int count;                              /* 0x10 */
} ActorBlock;

typedef struct LASERBOLTBASE_Troupe {
    char pad_00[8];
    ActorBlock *blocks;                     /* 0x08 */
    char pad_0C[8];
    const ACTOR_Type *type;                 /* 0x14 */
    char pad_18[4];
    const LASERBOLTBASE_Config *config;     /* 0x1C */
} LASERBOLTBASE_Troupe;

typedef struct TroupeCount {
    int value;                              /* 0x00 */
} TroupeCount;

/* number of live troupes */
extern TroupeCount D_L01_0026CD60;

/* the live troupes */
extern LASERBOLTBASE_Troupe *D_L01_003B2C88[];

extern float sqrtf(float x);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Gives the vector unit length and returns the length it had. A vector that is nearly zero is
   copied as it is, and the result is 0. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, scale;

    if (square < 9.53674316e-07f) {
        out->x = v->x;
        out->y = v->y;
        out->z = v->z;
        return 0.0f;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return length;
}

int LASERBOLTBASE_ReflectInSphere__FPC4VEC3f(const VEC3 *center, float radius)
{
    int reflected = 0;
    int i;

    for (i = 0; i < D_L01_0026CD60.value; i++) {
        LASERBOLTBASE_Troupe *troupe = D_L01_003B2C88[i];
        unsigned int size = troupe->type->actorSize;
        ActorBlock *block;

        for (block = troupe->blocks; block != 0; block = block->next) {
            LASERBOLTBASE_Actor *actor = block->actors;
            LASERBOLTBASE_Actor *end = actor + block->count;

            for (; actor != end; actor = (LASERBOLTBASE_Actor *)((char *)actor + size)) {
                VEC3 pos;
                VEC3 direction;
                float distance;

                Copy(&pos, &actor->origin);
                AddScaled(&pos, &pos, &actor->dir, troupe->config->speed * actor->time);
                Subtract(&direction, &pos, center);
                distance = Normalize(&direction, &direction);
                if (distance == 0.0f) {
                    actor->time = 1e30f;
                } else if (distance < radius) {
                    actor->time = 0.0f;
                    Copy(&actor->dir, &direction);
                    reflected++;
                    AddScaled(&actor->origin, &pos, &actor->dir, 0.5f);
                }
            }
        }
    }
    return reflected;
}
