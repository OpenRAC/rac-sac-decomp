/* GadgetBotRappel_PostAnimCallback__FP4Moby -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the object carried by a rappelling gadget bot attached to the bot's
 * hand bone, then runs the bot's effect callbacks.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
} Moby;

typedef struct EffectCallbackManager {
    int count;                      /* 0x00 */
} EffectCallbackManager;

typedef struct RappelState {
    char pad_00[8];
    Moby *pickup;                   /* 0x08 */
    char pad_0C[4];
    EffectCallbackManager effects;  /* 0x10 */
} RappelState;

extern const VEC3 D_L01_002AC0C8;
extern const VEC3 D_L01_002AC0D8;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out,
                                                            unsigned int bone, int flag, int t);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m,
                                                           const VEC3 *v);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self,
                                                            Moby *object);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void ResetW(MATRIX4 *m)
{
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

static __inline__ unsigned int GetModelId(const Moby *moby)
{
    return moby->type->forms[moby->form].id;
}

void GadgetBotRappel_PostAnimCallback__FP4Moby(Moby *self)
{
    RappelState *state = self->state;
    MATRIX4 hand;
    const VEC3 *offset;

    if (state->pickup != 0) {
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &hand, 13, 1, 0);
        if (self->mode != 6) {
            if (GetModelId(state->pickup) == 0xEA6400D2)
                offset = &D_L01_002AC0D8;
            else
                offset = &D_L01_002AC0C8;

            Copy((VEC3 *)&state->pickup->matrix.row[0], (VEC3 *)&hand.row[1]);
            if (GetModelId(state->pickup) == 0xEA6400D2) {
                Copy((VEC3 *)&state->pickup->matrix.row[2], (VEC3 *)&hand.row[2]);
                Negate((VEC3 *)&state->pickup->matrix.row[1], (VEC3 *)&hand.row[0]);
            } else {
                Copy((VEC3 *)&state->pickup->matrix.row[2], (VEC3 *)&hand.row[0]);
                Copy((VEC3 *)&state->pickup->matrix.row[1], (VEC3 *)&hand.row[2]);
            }
            VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&state->pickup->matrix.row[3],
                                                           &hand, offset);
            Add((VEC3 *)&state->pickup->matrix.row[3], (VEC3 *)&hand.row[3]);
            ResetW(&state->pickup->matrix);
        }
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
