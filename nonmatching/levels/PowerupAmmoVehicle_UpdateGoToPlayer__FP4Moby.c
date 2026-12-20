/* PowerupAmmoVehicle_UpdateGoToPlayer__FP4Moby -- 820 bytes. LEVEL8.REL 0x0C0A40 (3 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x6; 21 of 205 words differ.
 * The float arithmetic and control flow match retail, but register numbers
 * differ: the upper half of the global player-moby address and the pointer
 * to the pickup's position are held in different registers than retail, and
 * the speed-field pointer temporary claims a register earlier. In the
 * second half this also shifts where a constant is loaded and where the
 * global is reloaded. Register allocation with some scheduling fallout.
 *
 * Per-frame steering for an ammo pickup: if the player is within range the
 * pickup is collected, if very far it is destroyed, otherwise the pickup
 * moves along its direction at a growing speed capped at 1 and its
 * direction is blended toward the player at a rate that depends on the
 * speed.
 *
 * Reopen with the speed clamp written as a small inline helper taking
 * pointers, since retail visibly selects between a stack copy of 1.0 and
 * the speed field by address. The helper's arguments would supply that
 * selection without the named speed-pointer temporary that currently takes
 * the register first.
 */
extern float sqrtf(float x);

struct PLAYER;

typedef struct Homing {
    float dir[3];       /* 0x00 */
    float speed;        /* 0x0C */
} Homing;

typedef struct Moby {
    char pad_00[0x30];
    float pos[4];       /* 0x30 */
    char pad_40[0x14];
    Homing *h;          /* 0x54 */
    struct PLAYER **pp;   /* 0x58 */
} Moby;

extern Moby *g_cvPMoby;

extern void PowerupAmmoVehicle_PlayerPickup__FP4MobyP6PLAYER(Moby *o, struct PLAYER *p);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *o, int a, int b, int c);

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void MulAdd3(float *out, float *a, float *b, float s)
{
    out[0] = a[0] + b[0] * s;
    out[1] = a[1] + b[1] * s;
    out[2] = a[2] + b[2] * s;
}

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

void PowerupAmmoVehicle_UpdateGoToPlayer__FP4Moby(Moby *self)
{
    float d[4];
    float e[4];
    float lim[4];
    float *pick;
    float *spd;
    float len2;
    float inv;
    Homing *h;
    struct PLAYER **pp;
    float dist2;

    h = self->h;
    pp = self->pp;
    Copy3(d, g_cvPMoby->pos);
    d[1] = d[1] + 0.6f;
    Sub3(d, d, self->pos);
    dist2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (dist2 < 0.5625f) {
        PowerupAmmoVehicle_PlayerPickup__FP4MobyP6PLAYER(self, *pp);
    } else if (1024.0f < dist2) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        spd = &h->speed;
        MulAdd3(self->pos, self->pos, h->dir, h->speed);
        h->speed = h->speed + 0.060000002f;
        lim[0] = 1.0f;
        pick = lim;
        if (h->speed < 1.0f)
            pick = spd;
        h->speed = *pick;
        Copy3(e, g_cvPMoby->pos);
        e[1] = e[1] + 0.6f;
        Sub3(e, e, self->pos);
        len2 = e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
        if (!(len2 < 9.5367432e-07f)) {
            inv = 1.0f / sqrtf(len2);
            e[0] = e[0] * inv;
            e[1] = e[1] * inv;
            e[2] = e[2] * inv;
        }
        if (h->speed < 1.0f) {
            h->dir[0] = (e[0] - h->dir[0]) * 0.08f + h->dir[0];
            h->dir[1] = (e[1] - h->dir[1]) * 0.08f + h->dir[1];
            h->dir[2] = (e[2] - h->dir[2]) * 0.08f + h->dir[2];
        } else if (h->dir[1] > 0.0f) {
            h->dir[0] = (e[0] - h->dir[0]) * 0.2f + h->dir[0];
            h->dir[1] = (e[1] - h->dir[1]) * 0.2f + h->dir[1];
            h->dir[2] = (e[2] - h->dir[2]) * 0.2f + h->dir[2];
        } else {
            h->dir[0] = e[0];
            h->dir[1] = e[1];
            h->dir[2] = e[2];
        }
    }
}
