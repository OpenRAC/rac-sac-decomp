/* MAGNABOOTS_JumpFallCheckLanding__FP7RATCHET -- 404 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * While the player is falling, probes the ground below. On contact it snaps
 * the position to the hit point, sets the landing time from the speed into
 * the slope, clears the velocity and returns 1; otherwise it returns 0.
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

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int MAGNABOOTS_JumpFallCheckLanding__FP7RATCHET(RATCHET *self)
{
    Vec4 contact;
    float dot;
    int result;
    int status;

    if (self->state_B08 != 2)
        return 0;
    result = MAGNABOOTS_CheckGroundCollNormal__FP4VEC4N20P15CollSurfaceInfofffP15PLR_FALL_STATUS(&self->position, &self->normal, &contact, 0, 0.0f, 0.75f, 3.0f, &status);
    if (!MAGNABOOTS_CheckForFallOut__FP7RATCHET15PLR_FALL_STATUST1(self, result, status) && result == 0) {
        Copy4(&self->position, &contact);
        self->mode_CE0 = 4;
        dot = Dot(&self->normal, &self->adjustment);
        if (dot <= -0.38f)
            self->landing_AF0 = 14.0f * (1.0f / 50.0f);
        else if (dot <= -0.156f)
            self->landing_AF0 = 6.0f * (1.0f / 50.0f);
        else
            self->landing_AF0 = 0.0f;
        Copy4(&self->adjustment, &G_ZeroVector);
        return 1;
    }
    return 0;
}
