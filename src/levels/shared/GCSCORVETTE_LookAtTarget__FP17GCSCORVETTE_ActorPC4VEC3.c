/* GCSCORVETTE_LookAtTarget__FP17GCSCORVETTE_ActorPC4VEC3 -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims the corvette at a target point when the target is far enough away,
 * using the normalised direction to it.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_104920.c.
 */

typedef struct { float x, y, z; } V3;

typedef struct GCSCORVETTE_Actor {
    char pad0[0xC0];
    V3 pos;                             /* 0xC0 */
} GCSCORVETTE_Actor;

extern float sqrtf(float x);
extern void GCSCORVETTE_LookAt__FP17GCSCORVETTE_ActorPC4VEC3fff(GCSCORVETTE_Actor *self,
    V3 *dir, float a, float b, float c);

static inline unsigned char normalize(V3 *out, V3 *in)
{
    float l2;
    float len;
    float inv;

    l2 = in->x * in->x + in->y * in->y + in->z * in->z;
    if (l2 < 9.5367431640625e-07f)
        return 0;
    len = sqrtf(l2);
    inv = 1.0f / len;
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
    return 1;
}

static inline void vsub(V3 *out, V3 *a, V3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void GCSCORVETTE_LookAtTarget__FP17GCSCORVETTE_ActorPC4VEC3(GCSCORVETTE_Actor *self, V3 *target)
{
    V3 d;
    V3 n;

    vsub(&d, target, &self->pos);
    if (normalize(&n, &d))
        GCSCORVETTE_LookAt__FP17GCSCORVETTE_ActorPC4VEC3fff(self, &n, 3.1415927f, 0.2617994f,
            0.08726647f);
}
