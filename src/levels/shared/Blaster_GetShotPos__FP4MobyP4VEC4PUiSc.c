/* Blaster_GetShotPos__FP4MobyP4VEC4PUiSc -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the world positions the blaster fires from: one muzzle point, or two
 * side by side from the third weapon level on, taken from the second blaster when
 * that one shoots. Stores the number of points when asked to.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0x0C];
    struct Moby *second;        /* 0x0C */
} BlasterState;

typedef struct Moby {
    char pad_00[0x58];
    BlasterState *state;        /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x5C];
    unsigned int level;         /* 0x5C */
} GadgetData;

extern VEC4 D_L03_002D65F0;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Blaster_GetShotPos__FP4MobyP4VEC4PUiSc(Moby *self, VEC4 *out, unsigned int *count, signed char hand)
{
    VEC4 offset[2];
    BlasterState *state = self->state;
    unsigned int num;
    unsigned int i;

    if (GADGET_GetData__FUi(2)->level >= 3) {
        num = 2;
        Copy(&offset[0], &D_L03_002D65F0);
        Copy(&offset[1], &D_L03_002D65F0);
        offset[0].z += 0.2f;
        offset[1].z -= 0.2f;
    } else {
        num = 1;
        Copy(&offset[0], &D_L03_002D65F0);
    }
    for (i = 0; i < num; i++) {
        if (hand == 1 && state->second != 0) {
            VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&out[i], state->second, &offset[i]);
        } else {
            VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&out[i], self, &offset[i]);
        }
    }
    if (count != 0) {
        *count = num;
    }
}
