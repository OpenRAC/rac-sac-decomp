/* EnemyVehicleTorpedo_Fire__FP4MobyN20bP4VEC3 -- 236 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches the torpedo at a target and starts its spray, trail and sound. An
 * optional offset is copied into the torpedo's state; the height is then cleared
 * in the caller's vector, not in the copy.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct TorpedoState {
    Moby *target;               /* 0x00 */
    Moby *owner;                /* 0x04 */
    float turnSpeed;            /* 0x08 */
    int spray;                  /* 0x0C */
    char trail[0x20];           /* 0x10 */
    unsigned char homing;       /* 0x30 */
    char pad_31[3];
    VEC3 offset;                /* 0x34 */
    float fallSpeed;            /* 0x40 */
    float scale;                /* 0x44 */
    int unk_48;                 /* 0x48 */
    unsigned int sound;         /* 0x4C */
    unsigned char dodged;       /* 0x50 */
} TorpedoState;

struct Moby {
    VEC3 right;                 /* 0x00 */
    float rightW;
    VEC3 up;                    /* 0x10 */
    float upW;
    VEC3 forward;               /* 0x20 */
    float forwardW;
    VEC3 pos;                   /* 0x30 */
    float posW;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    TorpedoState *state;        /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
};

static __inline__ void VecCopy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE g_l06rSoundHandle[];
extern char D_L17_0022F868[];

extern void BoatSpray_Reset__FP9BoatSpray(void *spray);
extern void BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(void *trail, const void *config);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ void VecZero(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

void EnemyVehicleTorpedo_Fire__FP4MobyN20bP4VEC3(Moby *self, Moby *target, Moby *owner, int homing, VEC3 *offset)
{
    TorpedoState *state = self->state;

    state->target = target;
    state->owner = owner;
    state->homing = homing;
    state->turnSpeed = 0.0f;
    state->dodged = 0;
    state->fallSpeed = 0.0f;
    BoatSpray_Reset__FP9BoatSpray(&state->spray);
    BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(state->trail, D_L17_0022F868);
    if (offset != 0) {
        VecCopy(&state->offset, offset);
        offset->y = 0.0f;
    } else {
        VecZero(&state->offset);
    }
    VehicleSection_RegisterDynamicMoby__FP4Moby(self);
    self->timer = 100.0f;
    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, GetSound(g_l06rSoundHandle, 19), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    self->mode = 2;
}
