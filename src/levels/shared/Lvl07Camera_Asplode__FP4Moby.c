/* Lvl07Camera_Asplode__FP4Moby -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows up a security camera: explosion, noise and sound; then gives back its attack
 * slot and destroys its status effects.
 * Adapted from rac-sac-decomp src/levels/shared/ArenaTyranoid_Term__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct SOUND_ASSET_HANDLE {
    u32 word_00;
    u32 word_04;
} SOUND_ASSET_HANDLE;

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct Effect {
    struct Effect *next;                    /* 0x00 */
    struct Effect *prev;                    /* 0x04 */
    const VMethod *vtbl;                    /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *head;                           /* 0x00 */
} EffectList;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    u16 flags;                              /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];                   /* 0x000 */
    char pad_180[0x14];
    u8 numActive;                           /* 0x194 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;                   /* 0x58 */
} ControllerMoby;

typedef struct Params {
    char pad_00[0x34];
    ControllerMoby *controller;             /* 0x34 */
} Params;

typedef struct State {
    char pad_00[0x20];
    u8 slot;                                /* 0x20 */
    char pad_21[3];
    EffectList effects;                     /* 0x24 */
} State;

typedef struct Moby {
    char pad_00[0x30];
    float pos[4];                           /* 0x30 */
    char pad_40[0x14];
    Params *params;                         /* 0x54 */
    State *state;                           /* 0x58 */
} Moby;

/* A noise that enemies can hear. */
typedef struct AudioEventInfo {
    float unk_00;                           /* 0x00 */
    float unk_04;                           /* 0x04 */
    float unk_08;                           /* 0x08 */
    float unk_0C;                           /* 0x0C */
    u32 unk_10;                             /* 0x10 */
    u8 unk_14;                              /* 0x14 */
} AudioEventInfo;

extern AudioEventInfo D_L01_002ACC98;
extern SOUND_ASSET_HANDLE D_L01_003B07E8;

extern void *memset(void *dst, int value, u32 size);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(u32 id, const void *pos);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const void *pos, u32 e, int f);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance, u8 b, int c);

/* Frees an attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(ControllerMoby *controller, u32 slot)
{
    if (slot != 0xFF) {
        ControllerData *data = controller->data;
        AttackSlot *entry = &data->slots[slot];

        if (entry->flags & 1) {
            data->numActive--;
        }
        memset(entry, 0, sizeof(AttackSlot));
    }
}

/* Two methods of an effect: ending it on the enemy tells whether it was still
 * running, removing it from the list returns nothing. */
typedef int (*EffectEndMethod)();

typedef void (*EffectRemoveMethod)();

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

static __inline__ void MakeNoise(const AudioEventInfo *info, const void *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(
        info->unk_00, info->unk_04, info->unk_08, info->unk_0C, pos, info->unk_10, info->unk_14);
}

void Lvl07Camera_Asplode__FP4Moby(Moby *self)
{
    State *state = self->state;
    Params *params = self->params;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, self->pos);
    MakeNoise(&D_L01_002ACC98, self->pos);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B07E8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    ReleaseSlot(params->controller, state->slot);
    DestroyEffects(&state->effects, self);
}
