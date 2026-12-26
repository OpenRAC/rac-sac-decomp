/* AcidSplat_DecalUpdateOnly__FP9PAR_Group -- 984 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the fresh acid decals of a group throw up a spark now and then, in the
 * plane of the decal and with the size the decal has reached on its ramp.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct DecalRamp {
    float start;                            /* 0x00 */
    unsigned char alpha;                    /* 0x04 */
    char pad_05[3];
    float size;                             /* 0x08 */
    char pad_0C[4];
    float sizeRate;                         /* 0x10 */
    char pad_14[0x10];
} DecalRamp;

typedef struct DecalConfig {
    char pad_00[0x10];
    DecalRamp *ramps;                       /* 0x10 */
} DecalConfig;

typedef struct Decal {
    float life;                             /* 0x00 */
    char pad_04[4];
    DecalConfig *config;                    /* 0x08 */
    int ramp;                               /* 0x0C */
    VEC3 pos;                               /* 0x10 */
    VEC3 axis;                              /* 0x1C */
    VEC3 normal;                            /* 0x28 */
    char pad_34[4];
} Decal;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

extern int rand(void);
extern float sqrtf(float x);
extern const VEC3 G_UpVector;
extern unsigned int D_L30_0029A208[2];
extern void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(unsigned int kind, const VEC3 *pos,
    const VEC3 *velocity, float size, float sizeRate, float life, float fadeTime, float spin, float gravity,
    unsigned int color, float drag, int blend, unsigned int texture, float unk13, int unk14, int unk15, int unk16);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void SetXYZ(VEC4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Gives a vector a new length, or takes a default one when it is near zero. */
static __inline__ void SetLength(VEC4 *out, const VEC4 *in, float length, const VEC3 *other)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;

    if (square < 9.5367431640625e-07f) {
        SetXYZ(out, other->x, other->y, other->z);
    } else {
        float scale = length / sqrtf(square);

        SetXYZ(out, scale * in->x, scale * in->y, scale * in->z);
    }
}

static __inline__ float Jitter(float size)
{
    return size * ((float)rand() * (1.0f / 2147483648.0f)) - size * 0.5f;
}

static __inline__ void SpawnSpark(const VEC3 *pos, const VEC3 *velocity, float size, float life, unsigned int color)
{
    SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(1, pos, velocity, size, -0.0015f, life, 15.0f,
        0.02f, 0.0f, color, 1.0f, 1, 0x7D, 0.0f, 1, 0, 0);
}

void AcidSplat_DecalUpdateOnly__FP9PAR_Group(PAR_Group *group)
{
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        Decal *p = (Decal *)node->data + node->first;
        Decal *last = p + node->count;

        do {
            float age = 1.0f - p->life;

            if (age < 0.8f && rand() % 15 <= 0) {
                DecalRamp *ramp = &p->config->ramps[p->ramp];
                float size = ramp->size + ramp->sizeRate * (age - ramp->start);
                float speed = RandomFloat(0.005f, 0.04f);
                VEC4 velocity;
                VEC3 pos;
                int faded;

                Cross(&velocity, &p->normal, &p->axis);
                velocity.w = 0.0f;
                SetLength(&velocity, &velocity, speed, &G_UpVector);
                faded = ramp->alpha != 0x80;
                pos.x = p->pos.x + Jitter(size);
                pos.y = p->pos.y;
                pos.z = p->pos.z + Jitter(size);
                SpawnSpark(&pos, (const VEC3 *)&velocity, size * 0.7f, RandomFloat(16.0f, 50.0f), D_L30_0029A208[faded]);
            }
            p++;
        } while (p != last);
    }
}
