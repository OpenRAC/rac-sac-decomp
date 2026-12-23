/* PirateCannon_Fire__FP4Mobyb -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a cannon shot from the muzzle, tells the gunner to play its firing
 * animation and plays the sound. Returns 0 when the cannon is not ready.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct CannonParams {
    char pad_00[4];
    Moby *gunner;               /* 0x04 */
} CannonParams;

typedef struct CannonState {
    char pad_00[0x8C];
    VEC3 target;                /* 0x8C */
    char pad_98[8];
    unsigned char ready;        /* 0xA0 */
} CannonState;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    CannonParams *params;       /* 0x54 */
    CannonState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
};

extern void PirateCannonShot_Fire__FPC4VEC3T0P4Moby(const VEC3 *from, const VEC3 *target, Moby *owner);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float volume, float pitch, int flag, float a, float b, float c);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

int PirateCannon_Fire__FP4Mobyb(Moby *self, int checkReady)
{
    CannonState *state = self->state;
    CannonParams *params = self->params;
    VEC3 muzzle;

    if (checkReady && !state->ready)
        return 0;
    if (params->gunner != 0)
        params->gunner->flags |= 0x200000;
    AddScaled(&muzzle, (VEC3 *)&self->pos, (VEC3 *)&self->forward, 3.0f);
    AddScaled(&muzzle, &muzzle, (VEC3 *)&self->up, 2.0f);
    PirateCannonShot_Fire__FPC4VEC3T0P4Moby(&muzzle, &state->target, self);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x2B5567AF, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    return 1;
}
