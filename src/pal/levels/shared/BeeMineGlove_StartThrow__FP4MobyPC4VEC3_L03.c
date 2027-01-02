/* BeeMineGlove_StartThrow__FP4MobyPC4VEC3 -- 164 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts throwing a bee mine at the given point: stores the target, takes one
 * round of ammunition and sets the timing of the throw.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;               /* 0x60 */
} GadgetData;

typedef struct GloveState {
    char pad_00[4];
    VEC3 target;            /* 0x04 */
    char pad_10[4];
    float unk_14;           /* 0x14 */
    float unk_18;           /* 0x18 */
} GloveState;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;        /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;         /* 0x40 */
    char pad_44;
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    GloveState *state;      /* 0x58 */
} Moby;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void BeeMineGlove_StartThrow__FP4MobyPC4VEC3(Moby *self, const VEC3 *target)
{
    GloveState *state;
    GadgetData *data;

    if (self->type->id == 0x802FD8C8) {
        state = self->state;
        data = GADGET_GetData__FUi(4);
        CopyVec3(&state->target, target);
        data->ammo--;
        state->unk_14 = 360.0f * (1.0f / 50.0f);
        state->unk_18 = 42.0f * (1.0f / 50.0f);
        self->mode = 5;
    }
}
