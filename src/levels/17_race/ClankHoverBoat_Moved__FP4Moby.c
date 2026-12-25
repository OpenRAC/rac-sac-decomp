/* ClankHoverBoat_Moved__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when the hover boat was moved: its three trails and the vehicle's sections
 * move along.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct BoatTrail { int data[8]; } BoatTrail;

typedef struct HoverBoat {
    char pad_00[0x1FC];
    BoatTrail trails[3];            /* 0x1FC */
    int sprays[2];                  /* 0x25C */
    VEC3 lastPos;                   /* 0x264 */
} HoverBoat;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    HoverBoat *state;               /* 0x58 */
} Moby;

extern void RIBBON_Translate__FP25RIBBON_LinearVOffsetGroupPC4VEC3(void *group, const VEC3 *offset);
extern void ClankVehicle_SectionTranslate__FP4Moby(Moby *moby);

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void ClankHoverBoat_Moved__FP4Moby(Moby *moby)
{
    HoverBoat *boat = moby->state;
    VEC3 offset;

    Vec3Sub(&offset, &moby->pos, &boat->lastPos);
    RIBBON_Translate__FP25RIBBON_LinearVOffsetGroupPC4VEC3(&boat->trails[0], &offset);
    RIBBON_Translate__FP25RIBBON_LinearVOffsetGroupPC4VEC3(&boat->trails[1], &offset);
    RIBBON_Translate__FP25RIBBON_LinearVOffsetGroupPC4VEC3(&boat->trails[2], &offset);
    ClankVehicle_SectionTranslate__FP4Moby(moby);
}
