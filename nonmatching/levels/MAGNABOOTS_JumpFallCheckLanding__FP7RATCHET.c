/* MAGNABOOTS_JumpFallCheckLanding__FP7RATCHET -- 404 bytes. LEVEL3.REL 0x13EDF8 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC; 12 of 101 words differ.
 * The prologue differs first: retail saves the float register after the
 * integer registers, while the attempt saves it first. Later the attempt
 * puts the constant 4 and the adjustment pointer in different registers
 * than retail does, so several loads and stores use a different base
 * register. Retail also has a register move where the attempt has a no-op,
 * and its last store goes straight off the player base where the attempt
 * goes through the pointer. Mixed frame scheduling and register allocation.
 *
 * While the player is falling (state 2), probes the ground below. On
 * contact it snaps the position to the hit point, sets a landing value from
 * the slope using two thresholds, copies a zero vector over the stored
 * adjustment vector, and returns 1. It returns 0 otherwise.
 *
 * Reopen with the zero-vector copy written as plain field stores to the
 * player, with the position, normal and adjustment aliases all dropped; the
 * one direct-field form that was tried, and measured worse, kept them.
 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct RATCHET {
    char pad_000[0x30];
    Vec4 position;
    char pad_040[0x1AC];
    Vec4 normal;
    char pad_1FC[0x8F4];
    float landing_AF0;
    char pad_AF4[0x14];
    int state_B08;
    char pad_B0C[0x1C4];
    Vec4 adjustment;
    int mode_CE0;
} RATCHET;

extern Vec4 G_ZeroVector;

extern int MAGNABOOTS_CheckGroundCollNormal__FP4VEC4N20P15CollSurfaceInfofffP15PLR_FALL_STATUS(Vec4 *pos, Vec4 *normal, Vec4 *contact, void *info, float a, float b, float c, int *status);
extern int MAGNABOOTS_CheckForFallOut__FP7RATCHET15PLR_FALL_STATUST1(RATCHET *self, int result, int status);

static __inline__ void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

int MAGNABOOTS_JumpFallCheckLanding__FP7RATCHET(RATCHET *self)
{
    Vec4 *position;
    Vec4 *normal;
    Vec4 *adjustment;
    Vec4 contact;
    float dot;
    int result;
    int kind;

    if (self->state_B08 != 2)
        return 0;
    position = &self->position;
    normal = &self->normal;
    result = MAGNABOOTS_CheckGroundCollNormal__FP4VEC4N20P15CollSurfaceInfofffP15PLR_FALL_STATUS(position, normal, &contact, 0, 0.0f, 0.75f, 3.0f, &kind);
    if (!MAGNABOOTS_CheckForFallOut__FP7RATCHET15PLR_FALL_STATUST1(self, result, kind) && result == 0) {
        adjustment = &self->adjustment;
        position->x = contact.x;
        position->y = contact.y;
        position->z = contact.z;
        position->w = contact.w;
        self->mode_CE0 = 4;
        dot = normal->x * adjustment->x + normal->y * adjustment->y + normal->z * adjustment->z;
        if (dot <= -0.38f)
            self->landing_AF0 = 0.23333334922790527f;
        else if (dot <= -0.156f)
            self->landing_AF0 = 0.10000000894069672f;
        else
            self->landing_AF0 = 0.0f;

        Copy4(adjustment, &G_ZeroVector);
        return 1;
    }
    return 0;
}
