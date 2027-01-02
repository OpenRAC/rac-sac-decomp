/* PostAnimCallback__14QwarkLaserEyesP4Moby -- 396 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Extends the laser eyes along the direction of the head, damages the moby they
 * hit and moves the ends of the beams.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct EyeState {
    char pad_000[0x138];
    VEC3 beamStart;                         /* 0x138 */
    VEC3 beamEnd;                           /* 0x144 */
} EyeState;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    EyeState *state;                        /* 0x58 */
} Moby;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct Line_Group {
    char unk_00[0x60];
} Line_Group;

typedef struct QwarkLaserEyes {
    int unk_00[2];                          /* 0x00 */
    const VMethod *vtbl;                    /* 0x08 */
    Moby *moby;                             /* 0x0C */
    Line_Group lines[3];                    /* 0x10 */
    float length;                           /* 0x130 */
} QwarkLaserEyes;

typedef struct CollSurfaceInfo {
    char unk_00[0x10];
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    int unk_18[2];                          /* 0x18 */
} CollSurfaceInfo;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *mtx, unsigned int bone, int flag, int t);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int source, unsigned int type, VEC3 *dir, VEC3 *pos, Moby *attacker);

/* out = base + dir * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

void PostAnimCallback__14QwarkLaserEyesP4Moby(QwarkLaserEyes *self, Moby *moby)
{
    EyeState *state = self->moby->state;
    MATRIX4 head;
    VEC3 dir;
    CollSurfaceInfo info;
    float distance;

    self->length += 60.0f * (1.0f / 25.0f);
    if (self->length > 30.0f) {
        self->length = 30.0f;
    }
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &head, 12, 1, 0);
    dir.x = head.row[0].x;
    dir.y = 0.0f;
    dir.z = head.row[0].z;
    distance = self->length;
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, (VEC3 *)&head.row[3], &dir, self->length, 0x68, 0, 0, 0)
        && info.type == 2) {
        ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(info.moby, 0x834E36AA, 0x834E36AA, (VEC3 *)&moby->forward, (VEC3 *)&moby->pos, moby);
    }
    AddScaled(&state->beamStart, (VEC3 *)&head.row[3], (VEC3 *)&head.row[0], 0.75f);
    AddScaled(&state->beamEnd, &state->beamStart, &dir, distance);
}
