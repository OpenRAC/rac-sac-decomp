/* ChuuninFireball_Init__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the content of the fireball and clears its turning speed
 * and angle and its timer.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct ChuuninFireballContent {
    char pad_00[0x4];
    const void *vtbl; /* 0x04 */
    VEC2 turn; /* 0x08, speed and angle */
} ChuuninFireballContent;

typedef struct Moby {
    char pad_00[0x58];
    ChuuninFireballContent *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
} Moby;

extern const VEC3 g_zeroVec3;
extern const char _vt$22ChuuninFireballContent[];

static __inline__ ChuuninFireballContent *Construct(ChuuninFireballContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$22ChuuninFireballContent;
    }
    return self;
}

static __inline__ void CopyXZ(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

int ChuuninFireball_Init__FP4Moby(Moby *self)
{
    ChuuninFireballContent *content = Construct(self->state);

    CopyXZ(&content->turn, &g_zeroVec3);
    self->timer = 0.0f;
    return 1;
}
