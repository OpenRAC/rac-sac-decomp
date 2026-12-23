/* CuffLinkBomb_Term__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the bomb's particles and, while it is on or heading for a carrier,
 * detaches it from the carrier's effects.
 */

struct EffectCallbackManager;
struct Moby;

typedef struct EffectCallback {
    char pad_00[0xC];
} EffectCallback;

typedef struct MobyFuncs {
    char pad_00[0x60];
    struct EffectCallbackManager *(*getEffectMan)(struct Moby *moby);   /* 0x60 */
} MobyFuncs;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyFuncs *funcs;         /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    const MobyType *type;           /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
} Moby;

typedef struct PAR_Group {
    char pad_00[0x14];
} PAR_Group;

typedef struct CuffLinkBombState {
    EffectCallback callback;        /* 0x00 */
    char pad_0C[0x28];
    Moby *carrier;                  /* 0x34 */
    char pad_38[4];
    PAR_Group particles;            /* 0x3C */
} CuffLinkBombState;

extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void Remove__21EffectCallbackManagerP14EffectCallback(struct EffectCallbackManager *self,
                                                             EffectCallback *callback);

void CuffLinkBomb_Term__FP4Moby(Moby *self)
{
    CuffLinkBombState *state = self->state;

    PAR_DestroyGroup__FP9PAR_Group(&state->particles);
    if (self->mode == 2 || self->mode == 3)
        Remove__21EffectCallbackManagerP14EffectCallback(
            state->carrier->type->funcs->getEffectMan(state->carrier), &state->callback);
}
