/* OperaSeaGod_SetEyePos__FP4Moby -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the eight eyes of the sea god at their offsets in the space of its body.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x14];
    struct SeaGodParams *params;            /* 0x54 */
} Moby;

typedef struct SeaGodParams {
    char pad_00[0x10];
    Moby *eyes[8];                          /* 0x10 */
} SeaGodParams;

extern VEC3 D_L18_0024D130[8];

static __inline__ void AddScaled(VEC4 *out, const VEC4 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

void OperaSeaGod_SetEyePos__FP4Moby(Moby *self)
{
    SeaGodParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        Moby *eye = params->eyes[i];

        AddScaled(&eye->pos, &self->pos, &self->right, D_L18_0024D130[i].x);
        AddScaled(&eye->pos, &eye->pos, &self->forward, D_L18_0024D130[i].y);
        AddScaled(&eye->pos, &eye->pos, &self->up, D_L18_0024D130[i].z);
    }
}
