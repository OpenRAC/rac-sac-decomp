/* NapalmBubble_PartUpdateOnly__FP9PAR_Group -- 1388 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Applies the damage at the position of every particle and spawns a sprite
 * there, and one time in five two more, the second at a random offset. Without
 * a parent matrix all three points are copied as the original does, although
 * only the first one is read; the original also sets the unread w of the
 * position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct BubbleParticle {
    char pad_00[0x10];
    VEC3 points[3];                         /* 0x10 */
    const MATRIX4 *parent;                  /* 0x34 */
    char pad_38[0x10];
} BubbleParticle;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

extern const VEC3 G_UpVector;
extern int rand(void);
extern void NapalmBubble_Damage__FPC4VEC3f(const VEC3 *pos, float unk1);
extern void VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(VEC3 *out, const MATRIX4 *m, const VEC3 *in, int count);
extern void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(unsigned int kind, const VEC3 *pos,
    const VEC3 *velocity, float size, float sizeRate, float life, float fadeTime, float spin, float gravity,
    unsigned int color, float drag, int blend, unsigned int texture, float unk13, int unk14, int unk15, int unk16);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ int RandomBelow(int limit)
{
    return rand() % limit;
}

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

/* The position part of a vector of four. */
static __inline__ const VEC3 *AsVec3(const VEC4 *v)
{
    return (const VEC3 *)v;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ void Scale(VEC4 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void SpawnSpark(unsigned int kind, const VEC3 *pos, const VEC3 *velocity, float size, float life,
    float fadeTime, float spin, float gravity, unsigned int color, int blend, unsigned int texture)
{
    SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(kind, pos, velocity, size, 0.0f, life, fadeTime,
        spin, gravity, color, 1.0f, blend, texture, 0.0f, 1, 0, 0);
}

void NapalmBubble_PartUpdateOnly__FP9PAR_Group(PAR_Group *group)
{
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        BubbleParticle *p = (BubbleParticle *)block->data + block->first;
        BubbleParticle *end = p + block->count;

        do {
            VEC3 points[3];
            VEC4 pos;
            VEC4 velocity;
            const MATRIX4 *parent;
            float speed;
            float life;
            float size;

            NapalmBubble_Damage__FPC4VEC3f(&p->points[0], 1.0f);
            parent = p->parent;
            if (parent != 0) {
                VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(points, parent, p->points, 3);
                Add(&points[0], (const VEC3 *)&parent->pos);
            } else {
                Copy(&points[0], &p->points[0]);
                Copy(&points[1], &p->points[1]);
                Copy(&points[2], &p->points[2]);
            }
            Copy((VEC3 *)&pos, &points[0]);
            pos.w = 1.0f;
            speed = RandomFloat(1.6f * (1.0f / 50.0f), 3.2f * (1.0f / 50.0f));
            life = RandomBelow(3) + 7;
            size = RandomFloat(0.05f, 0.15f);
            Scale(&velocity, &G_UpVector, speed);
            SpawnSpark(0, AsVec3(&pos), AsVec3(&velocity), 0.15f, life, life * 0.5f, -0.1f, -0.02f, 0xFF4080FF, 3, 0x57);
            if (RandomBelow(5) == 0) {
                unsigned int extra = RandomIndex((int)life);

                SpawnSpark(2, AsVec3(&pos), AsVec3(&velocity), size, life + extra, life * 0.666f, -0.1f,
                    0.6f * (1.0f / 50.0f), 0xFF808080, 1, 0x51);
                {
                    VEC4 offsetPos = { pos.x + RandomFloat(-0.05f, 0.05f), pos.y + RandomFloat(-0.05f, 0.05f),
                                      pos.z + RandomFloat(-0.05f, 0.05f) };

                    SpawnSpark(1, (const VEC3 *)&offsetPos, AsVec3(&velocity), size, life + extra, life * 0.666f, 0.05f,
                        0.6f * (1.0f / 50.0f), 0x80808080, 3, 0x51);
                }
            }
            p++;
        } while (p != end);
    }
}
