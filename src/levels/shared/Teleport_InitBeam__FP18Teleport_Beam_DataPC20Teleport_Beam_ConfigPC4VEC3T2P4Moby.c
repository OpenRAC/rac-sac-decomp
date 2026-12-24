/* Teleport_InitBeam__FP18Teleport_Beam_DataPC20Teleport_Beam_ConfigPC4VEC3T2P4Moby -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a beam from a start position towards a moby: unit direction,
 * start, up vector and target.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct Teleport_Beam_Data {
    VEC3 dir;                       /* 0x00 */
    VEC3 start;                     /* 0x0C */
    VEC3 up;                        /* 0x18 */
    Moby *moby;                     /* 0x24 */
    int unk_28;                     /* 0x28 */
} Teleport_Beam_Data;

extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Teleport_InitBeam__FP18Teleport_Beam_DataPC20Teleport_Beam_ConfigPC4VEC3T2P4Moby(
    Teleport_Beam_Data *data, const void *config, const VEC3 *start, const VEC3 *up, Moby *moby)
{
    data->unk_28 = 0;
    data->moby = moby;
    Copy(&data->start, start);
    Subtract(&data->dir, &moby->pos, start);
    Normalize(&data->dir);
    Copy(&data->up, up);
}
