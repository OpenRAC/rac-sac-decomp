/* SuckCannonManager_FireComet__FP4MobyPC4VEC3T1 -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires what the suck cannon has loaded: a comet, a TIE comet, or a spread of eight
 * card comets.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x20];
    unsigned int id;                /* 0x30 */
    char pad_34[8];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct SuckedMoby {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x28];
} SuckedMoby;

typedef struct Comet {
    float size;                     /* 0x00 */
    unsigned int form;              /* 0x04 */
    int kind;                       /* 0x08 */
} Comet;

typedef struct SuckCannonManagerState {
    struct PLAYER *owner;           /* 0x00 */
    unsigned int count;             /* 0x04 */
    SuckedMoby sucked[6];           /* 0x08 */
    Comet comets[1];                /* 0x110 */
} SuckCannonManagerState;

typedef struct PLAYER {
    char pad_00[0x3B4];
    Moby *gadget;                   /* 0x3B4 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x60];
    unsigned int ammo;              /* 0x60 */
} GadgetData;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void SuckCannonComet_Spawn__FP4MobyUiPC4VEC3T2f(Moby *cannon, unsigned int form, const VEC3 *pos, const VEC3 *velocity, float size);
extern void SuckCannonCometTie_Spawn__FP4MobyUiPC4VEC3T2f(Moby *cannon, unsigned int form, const VEC3 *pos, const VEC3 *velocity, float size);
extern void JackCard_LaunchComet__FPC4VEC3T0Ui(const VEC3 *pos, const VEC3 *velocity, unsigned int form);

void SuckCannonManager_FireComet__FP4MobyPC4VEC3T1(Moby *self, const VEC3 *pos, const VEC3 *velocity)
{
    SuckCannonManagerState *state = self->state;
    Moby *cannon;
    Comet *comet;
    unsigned int slot;
    unsigned int i;

    if (state->owner == 0)
        return;
    cannon = 0;
    if (state->owner->gadget != 0 && state->owner->gadget->type->id == 0x22F1B404)
        cannon = state->owner->gadget;
    if (cannon == 0)
        return;
    slot = GADGET_GetData__FUi(20)->ammo;
    comet = &state->comets[slot];
    if (comet->kind == 0) {
        SuckCannonComet_Spawn__FP4MobyUiPC4VEC3T2f(cannon, state->comets[slot].form, pos, velocity, state->comets[slot].size * 1.25f);
    } else if (comet->kind == 1) {
        SuckCannonCometTie_Spawn__FP4MobyUiPC4VEC3T2f(cannon, state->comets[slot].form, pos, velocity, state->comets[slot].size * 1.25f);
    } else {
        for (i = 0; i < 8; i++)
            JackCard_LaunchComet__FPC4VEC3T0Ui(pos, velocity, comet->form);
    }
}
