/* DamHydro_Update__FP4Mobyf -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes an electric effect from the pool on the first update, then turns
 * both turbine matrices and runs the controller of the hydro plant.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct DamHydroParams {
    char pad_00[0x0C];
    MATRIX4 *turbine0;          /* 0x0C */
    MATRIX4 *turbine1;          /* 0x10 */
} DamHydroParams;

typedef struct DamHydroState {
    struct Electric_Data *electric; /* 0x00 */
} DamHydroState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x54 - 0x47];
    DamHydroParams *params;     /* 0x54 */
    DamHydroState *state;       /* 0x58 */
} Moby;

extern struct Electric_Data *Electric_GetPooledData__Fv(void);
extern void VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(MATRIX4 *m,
                                                             float angle);
extern void DamHydro_UpdateController__FP4Moby(Moby *moby);

static __inline__ void ResetW(MATRIX4 *m)
{
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

void DamHydro_Update__FP4Mobyf(Moby *self, float dt)
{
    DamHydroParams *params = self->params;
    DamHydroState *state = self->state;

    switch (self->mode) {
    case 0:
        state->electric = Electric_GetPooledData__Fv();
        self->phase = 0;
        self->mode = 1;
    case 1:
        VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(params->turbine0, 0.20943951f);
        ResetW(params->turbine0);
        VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(params->turbine1, 0.20943951f);
        ResetW(params->turbine1);
        DamHydro_UpdateController__FP4Moby(self);
        break;
    }
}
