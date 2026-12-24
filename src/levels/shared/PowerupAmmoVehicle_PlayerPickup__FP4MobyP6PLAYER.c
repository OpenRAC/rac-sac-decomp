/* PowerupAmmoVehicle_PlayerPickup__FP4MobyP6PLAYER -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the ammo of a pickup to the player's vehicle, telling it whether the pickup's
 * form has one particular id, plays the pickup sound and starts the prompt time.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE { unsigned int bank, id; } SOUND_ASSET_HANDLE;

typedef struct VirtualMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void (*call)(void *self, int isKind);   /* 0x04 */
} VirtualMethod;

typedef struct VehicleState {
    char pad_00[0xF0];
    VirtualMethod *methods;                 /* 0xF0 */
} VehicleState;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    VehicleState *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float remaining;                        /* 0x70 */
} Moby;

struct PLAYER;

extern Moby *g_cvPMoby;
extern SOUND_ASSET_HANDLE g_globalSoundHandle[];

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle,
    const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *list, int index)
{
    return &list[index];
}

void PowerupAmmoVehicle_PlayerPickup__FP4MobyP6PLAYER(Moby *self, struct PLAYER *player)
{
    int isKind = self->type->forms[self->form].id == 0x25321B26;
    VehicleState *vehicle = g_cvPMoby->state;

    vehicle->methods[2].call((char *)vehicle + vehicle->methods[2].delta, isKind);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GetSound(g_globalSoundHandle, 5), &self->pos, 1.0f, 1.0f, 1,
        1.0f, 1.0f, 1.0f);
    self->flags |= 0x20;
    self->remaining = 2.5f;
    self->mode = 4;
}
