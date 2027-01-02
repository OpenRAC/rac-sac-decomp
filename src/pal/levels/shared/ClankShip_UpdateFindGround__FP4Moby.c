/* ClankShip_UpdateFindGround__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lowers the ship a little every frame until it reaches the floor; returns 1
 * once it stands on it. The result of the floor clamp is not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int ClankShip_UpdateFindGround__FP4Moby(Moby *moby)
{
    VEC3 ground;
    int landed;

    CopyVec(&ground, &moby->pos);
    GU_ClampToFloor__FP4VEC3fPfb(&ground, 7.0f, 0, 1);
    landed = 0;
    if (moby->pos.y < ground.y) {
        moby->pos.y = ground.y;
        landed = 1;
    } else {
        moby->pos.y -= 3.0f * (1.0f / 25.0f);
    }
    return landed;
}
