/* CLANK_GetInterestingObjectTarget__FP5CLANKPC4VEC3 -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ages the list of interesting objects and returns the one Clank should look
 * at: highest priority first, then the best placed in front, then the nearest.
 *
 * Two pairs of branches have the same body: the first object and a higher
 * priority, and the two ways to win at equal priority. The retail code itself
 * has these separate branches.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct InterestingObject {
    Moby *moby; /* 0x00 */
    char pad_04[0xC];
    int timer;    /* 0x10 */
    int priority; /* 0x14 */
} InterestingObject;

typedef struct CLANK {
    char pad_0000[0x30];
    VEC3 pos; /* 0x0030 */
    char pad_003C[0xFE0];
    InterestingObject interesting[10]; /* 0x101C */
} CLANK;

extern float sqrtf(float x);

static __inline__ float SetLength(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->y * v->y;
    float oldLength;

    if (scale < 9.53674316e-07f) {
        return 0.0f;
    }
    oldLength = sqrtf(scale);
    scale = length / oldLength;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return oldLength;
}

static __inline__ float FlatDirection(VEC2 *out, const VEC3 *from, const VEC3 *to)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
    return SetLength(out, 1.0f);
}

static __inline__ float FlatDot(const VEC3 *a, const VEC2 *b)
{
    return a->x * b->x + a->z * b->y;
}

static __inline__ InterestingObject *At(InterestingObject *list, int index)
{
    return &list[index];
}

InterestingObject *CLANK_GetInterestingObjectTarget__FP5CLANKPC4VEC3(CLANK *self, const VEC3 *facing)
{
    const VEC3 *pos = &self->pos;
    InterestingObject *best = 0;
    float bestDistance = 1.00000002e+30f;
    float bestDot = -1.0f;
    int i;

    for (i = 0; i < 10; i++) {
        InterestingObject *object = At(self->interesting, i);

        if (object->timer > 0) {
            Moby *moby = object->moby;

            if ((moby->flags & 0xF) != 1) {
                object->timer = 0;
            } else {
                VEC2 dir;

                object->timer--;
                if (best == 0) {
                    best = object;
                    bestDistance = FlatDirection(&dir, pos, &moby->pos);
                    bestDot = FlatDot(facing, &dir);
                } else if (object->priority > best->priority) {
                    best = object;
                    bestDistance = FlatDirection(&dir, pos, &moby->pos);
                    bestDot = FlatDot(facing, &dir);
                } else if (object->priority == best->priority) {
                    float distance = FlatDirection(&dir, pos, &moby->pos);
                    float dot = FlatDot(facing, &dir);

                    if (bestDot <= 0.258816093f) {
                        if (dot > bestDot) {
                            best = object;
                            bestDistance = distance;
                            bestDot = dot;
                        }
                    } else if (dot >= 0.258816093f && distance < bestDistance) {
                        best = object;
                        bestDistance = distance;
                        bestDot = dot;
                    }
                }
            }
        }
    }
    return best;
}
