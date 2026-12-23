/* PostAnimCallback__25HenchbotGondola_OnCarrierP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the character attached to the carrier: moves it so that the given bone sits at
 * the stored point of the carrier's space.
 */

typedef struct MATRIX4 MATRIX4;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct CarrierData {
    VEC3 localPos;              /* 0x00 */
    Moby *carrier;              /* 0x0C */
    int field_10;
    int attachMode;             /* 0x14 */
} CarrierData;

typedef struct CarrierOwner {
    char pad_00[0x0C];
    CarrierData *data;          /* 0x0C */
} CarrierOwner;

typedef struct OnCarrierState {
    void *vtable;
    CarrierOwner *owner;        /* 0x04 */
} OnCarrierState;

extern const MATRIX4 *HellaCarrier_GetWorldMatrix__FP4Moby(Moby *moby);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int arg3, int arg4);

static __inline__ void VecSub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VecAdd(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void PostAnimCallback__25HenchbotGondola_OnCarrierP4Moby(OnCarrierState *self, Moby *moby)
{
    CarrierData *data = self->owner->data;

    if (data->attachMode == 1 && data->carrier != 0) {
        VEC3 target;
        VEC3 bone;
        VEC3 offset;

        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&target, HellaCarrier_GetWorldMatrix__FP4Moby(data->carrier), &data->localPos);
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &bone, 8, 1, 0);
        VecSub(&offset, &moby->pos, &bone);
        VecAdd(&moby->pos, &offset, &target);
    }
}
