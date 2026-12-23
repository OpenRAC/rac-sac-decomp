/* SecurityLaserStatic_SetEffectState__FP4Mobyb -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the beam and the hum of a fixed laser on or off. The first time it is
 * switched on, the beam is measured against the world, its own collision left out.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[4];
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float length;                   /* 0x70 */
} Moby;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

/* One beam with its particle and line groups. */
typedef struct SecurityLaserBeam {
    char pad_000[0xC0];
    VEC3 from;                      /* 0x0C0 */
    VEC3 to;                        /* 0x0CC */
    char pad_0D8[0x19];
    unsigned char unk_F1;           /* 0x0F1 */
    char pad_0F2[0x22];
} SecurityLaserBeam;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGridStatic {
    char pad_00[8];
    unsigned short attributes;      /* 0x08 */
    char pad_0A[6];
} WorldGridStatic;

typedef struct WorldGrid {
    char pad_00[0x64];
    WorldGridStatic *statics;       /* 0x64 */
} WorldGrid;

typedef struct SecurityLaserParams {
    char beam[0x28];                /* 0x00 */
    char dusty[0x24];               /* 0x28 */
    char endBurst[4];               /* 0x4C */
} SecurityLaserParams;

typedef struct SecurityLaserState {
    SecurityLaserParams *params;    /* 0x000 */
    WorldGridIntersectResult link;  /* 0x004 */
    SecurityLaserBeam beam;         /* 0x00C */
    SoundHandle sound;              /* 0x120 */
    VEC3 normal;                    /* 0x124 */
} SecurityLaserState;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

extern WorldGrid G_dynaGrid[];
extern SoundHandle G_invalidSoundHandle;

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir,
    float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
                                                         const VEC3 *pos, float f0, float f1,
                                                         int flag, float f2, float f3, float f4);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void
SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(
    SecurityLaserBeam *beam, const void *dusty, const void *config, const void *endBurst);
extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(SecurityLaserBeam *beam);

/* Point at a distance along a direction. */
static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float distance)
{
    out->x = from->x + dir->x * distance;
    out->y = from->y + dir->y * distance;
    out->z = from->z + dir->z * distance;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Rays pass through an entry while its attribute 8 is set. */
static __inline__ void DisableStatic(const WorldGridIntersectResult *link)
{
    if (link->cell != 0xFFFF) {
        WorldGridStatic *statics = G_dynaGrid[link->grid].statics;

        if (statics != 0) {
            WorldGridStatic *entry = &statics[link->cell];

            entry->attributes |= 8;
        }
    }
}

static __inline__ void EnableStatic(const WorldGridIntersectResult *link)
{
    if (link->cell != 0xFFFF) {
        WorldGridStatic *statics = G_dynaGrid[link->grid].statics;

        if (statics != 0) {
            WorldGridStatic *entry = &statics[link->cell];

            entry->attributes &= ~8;
        }
    }
}

/* Measures the beam against the world, leaving the laser's own collision out. */
static __inline__ void MeasureBeam(Moby *self, SecurityLaserState *state)
{
    CollSurfaceInfo info;

    PointAlong(&state->beam.from, (VEC3 *)&self->matrix.row[3],
               (VEC3 *)&self->matrix.row[2], 0.15f);
    DisableStatic(&state->link);
    MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
        &self->length, &info, &state->beam.from, (VEC3 *)&self->matrix.row[2], 25.0f,
        0x4008, 0x4000, 0, 0);
    EnableStatic(&state->link);
    PointAlong(&state->beam.to, &state->beam.from, (VEC3 *)&self->matrix.row[2],
               self->length);
    CopyVec3(&state->normal, &info.normal);
}

static __inline__ void SetPhase(Moby *self, int phase)
{
    self->phase = phase;
}

void SecurityLaserStatic_SetEffectState__FP4Mobyb(Moby *self, int on)
{
    SecurityLaserState *state = self->state;

    if (self->phase == 2)
        return;
    if (on) {
        if (self->mode == 0) {
            MeasureBeam(self, state);
            self->mode = 1;
        }
        if (self->phase == 0) {
            SetPhase(self, 1);
            SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(
                &state->beam, state->params->dusty, state->params->beam, state->params->endBurst);
            state->beam.unk_F1 = 1;
        }
        if (!SOUND_IsHandleValid__FUi(state->sound.id)) {
            VEC3 middle;

            PointAlong(&middle, &state->beam.from, (VEC3 *)&self->matrix.row[2],
                       self->length * 0.5f);
            state->sound.id = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
                0x89EC6BAB, 0xC757D009, &middle, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
    } else {
        if (self->phase == 1) {
            SetPhase(self, 0);
            SecurityLaserBeam_Stop__FP17SecurityLaserBeam(&state->beam);
        }
        if (SOUND_IsHandleValid__FUi(state->sound.id)) {
            SOUND_StopPositionalSound__FUib(state->sound.id, 0);
            state->sound = G_invalidSoundHandle;
        }
    }
}
