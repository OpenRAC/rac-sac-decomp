/* GCP_HitMoby__FP16GiantClankPlayerP4Mobyf18MobyDamageStrengthP4VEC313GCPMeleeSound -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages a moby with a melee blow, unless it is in the list of up to sixteen mobys
 * already struck. A moby of category 1 also gets the impact sound; the result of that
 * call is not used. When the damage lands, shows the punch card and adds the moby to
 * the list. The w component of the position given to the damage routine is never set.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    int field_00;
    int field_04;
} SOUND_ASSET_HANDLE;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(struct Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, struct Moby *attacker); /* 0x20 */
    char pad_24[0x4B - 0x24];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x58 - 0x44];
    struct GiantClankState *state;  /* 0x58 */
} Moby;

typedef struct GiantClankState {
    char pad_000[0xCDC];
    Moby *struck[16];               /* 0xCDC */
    int struckCount;                /* 0xD1C */
} GiantClankState;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} GiantClankPlayer;

extern SOUND_ASSET_HANDLE g_gcpMeleeSoundHandles[];
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void PunchCard_Show__FPC4VEC3(const VEC3 *pos);

static __inline__ void CopyPosition(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GCP_HitMoby__FP16GiantClankPlayerP4Mobyf18MobyDamageStrengthP4VEC313GCPMeleeSound(GiantClankPlayer *self, Moby *target, float damage, int strength, VEC3 *pos, int sound)
{
    GiantClankState *state = self->moby->state;
    VEC4 hitPos;
    int result;
    int i;

    if (state->struckCount < 16) {
        for (i = 0; i < state->struckCount; i++) {
            if (target == state->struck[i]) {
                return;
            }
        }
        if (target->type->category == 1) {
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&g_gcpMeleeSoundHandles[sound], pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        CopyPosition(&hitPos, pos);
        result = target->type->damage(target, damage, 2, strength, &hitPos, &self->moby->matrix.row[2], self->moby);
        if (result == 2 || result == 3) {
            PunchCard_Show__FPC4VEC3(pos);
            state->struck[state->struckCount] = target;
            state->struckCount++;
        }
    }
}
