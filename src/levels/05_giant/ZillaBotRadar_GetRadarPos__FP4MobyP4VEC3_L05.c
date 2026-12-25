/* ZillaBotRadar_GetRadarPos__FP4MobyP4VEC3 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a position a little above the origin of the radar. The height is written
 * twice, first copied and then raised.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ZillaBotRadar_GetRadarPos__FP4MobyP4VEC3(Moby *self, VEC3 *out)
{
    Copy(out, &self->pos);
    out->y += 5.5f;
}
