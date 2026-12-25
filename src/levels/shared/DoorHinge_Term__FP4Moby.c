/* DoorHinge_Term__FP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a hinged door: takes it out of the dynamic world grid, stops its sound and
 * breaks it into pieces. A door that stays broken does not come back.
 * The handle of the breaking sound and the result of the shrapnel call are not used.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct DoorHingeParams {
    unsigned char staysBroken;      /* 0x00 */
} DoorHingeParams;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct DoorHingeState {
    WorldGridTransientLink link;    /* 0x00 */
    float health;                   /* 0x18 */
    unsigned char open;             /* 0x1C */
    char pad_1D[3];
    unsigned int sound;             /* 0x20 */
} DoorHingeState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    DoorHingeParams *params;        /* 0x54 */
    DoorHingeState *state;          /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

extern SOUND_ASSET_HANDLE D_L16_003B9670[2];
extern unsigned int G_invalidSoundHandle;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float range, unsigned char priority, int loop);
extern int ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void LEVEL_DontRespawnMobyImmediate__FP4Moby(Moby *moby);

/* Takes the entry out of its cell list. */
static __inline__ void RemoveTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void DoorHinge_Term__FP4Moby(Moby *self)
{
    DoorHingeState *state = self->state;
    DoorHingeParams *params = self->params;

    RemoveTransient(&state->link);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        MOBY_StopSound__FUi(state->sound);
        state->sound = G_invalidSoundHandle;
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B9670[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0x2BDAF2A0);
    if (params->staysBroken)
        LEVEL_DontRespawnMobyImmediate__FP4Moby(self);
}
