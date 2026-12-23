/* HoloKnuckleAkimbo_Init__FP4Moby -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the second holo knuckle: clears its state, adds the two hand
 * manipulators and gives its model a name of its own.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct Moby;

typedef struct ANIM_Manipulator {
    char pad_00[0x24];
} ANIM_Manipulator;

typedef struct ANIM_Mixer {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} ANIM_Mixer;

typedef struct AkimboState {
    int unk_00;
    int unk_04;
    unsigned char unk_08;
    int unk_0C;
    int holo[16];                   /* 0x10 */
    int numHolo;                    /* 0x50 */
    ANIM_Manipulator hand;          /* 0x54 */
    VEC3 handScale;                 /* 0x78 */
    int unk_84;
    ANIM_Manipulator fist;          /* 0x88 */
    VEC3 fistScale;                 /* 0xAC */
} AkimboState;

typedef struct ApeObjVtbl {
    char pad_00[0x18];
    short getNameOffset;            /* 0x18 */
    short getNameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    const ApeObjVtbl *vtbl;         /* 0x0C */
} ApeObj;

typedef struct Moby {
    char pad_00[0x48];
    ANIM_Mixer *mixer;              /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[0x8];
    AkimboState *state;             /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern const char D_L01_002A7CE0[];

extern void HoloKnuckleAkimbo_PostAnimCallback__FP4Moby(Moby *moby);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *m, unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer, ANIM_Manipulator *m);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern char *strncat(char *dst, const char *src, unsigned int size);
extern void SetName__6ApeObjPCcb(ApeObj *self, const char *name, int flag);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ const char *GetName(ApeObj *object)
{
    return object->vtbl->getName((char *)object + object->vtbl->getNameOffset);
}

int HoloKnuckleAkimbo_Init__FP4Moby(Moby *self)
{
    AkimboState *state = self->state;
    unsigned int i;

    state->unk_00 = 0;
    state->unk_0C = 0;
    state->unk_08 = 0;
    state->unk_04 = 0;
    self->flags |= 0x40020;
    self->mixer->postAnim = HoloKnuckleAkimbo_PostAnimCallback__FP4Moby;
    for (i = 0; i < 16; i++) {
        state->holo[i] = 0;
    }
    state->numHolo = 0;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->hand, 3, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &state->hand);
    Set(&state->handScale, 1.0f, 1.0f, 1.0f);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->fist, 4, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &state->fist);
    Set(&state->fistScale, 1.5f, 1.5f, 1.5f);
    if (self->object != 0) {
        char name[32];

        strncpy(name, GetName(self->object), sizeof(name));
        strncat(name, D_L01_002A7CE0, sizeof(name));
        SetName__6ApeObjPCcb(self->object, name, 1);
    }
    return 1;
}
