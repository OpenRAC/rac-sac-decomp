/* Countess_SetPos__FP4VEC3 -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the Countess at the given position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern Moby *D_L07_0025AF5C;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Countess_SetPos__FP4VEC3(VEC3 *pos)
{
    CopyVec3(&D_L07_0025AF5C->pos, pos);
}
