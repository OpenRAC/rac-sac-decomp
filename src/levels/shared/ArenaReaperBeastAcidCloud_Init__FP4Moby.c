/* ArenaReaperBeastAcidCloud_Init__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the acid cloud: sets its life time, drops it to the floor and records the
 * start position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AcidCloud {
    VEC3 pos;     /* 0x00 */
    VEC3 lastPos; /* 0x0C */
    char pad_18[0x24];
    int unk_3C;
    int unk_40;
    int unk_44;
} AcidCloud;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x1C];
    AcidCloud *state; /* 0x58 */
    char pad_5C[0x14];
    float lifeTime; /* 0x70 */
} Moby;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int ArenaReaperBeastAcidCloud_Init__FP4Moby(Moby *moby)
{
    AcidCloud *cloud = moby->state;

    moby->lifeTime = 7.0f;
    cloud->unk_3C = 1;
    cloud->unk_40 = 0;
    cloud->unk_44 = 0;
    GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 10.0f, 0, 1);
    CopyVec3(&cloud->pos, &moby->pos);
    CopyVec3(&cloud->lastPos, &moby->pos);
    return 1;
}
