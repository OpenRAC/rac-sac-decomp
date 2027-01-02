/* ClankVehicleTorpedo_Fire__FP4VEC3T0P4MobyT2 -- 656 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a torpedo at the given position, flying along the given direction with a random
 * roll, registers it with the current section and starts its sounds. The result of the
 * second sound is dropped.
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

typedef struct TorpedoVars {
    struct Moby *target;            /* 0x00 */
    struct Moby *owner;             /* 0x04 */
    int timer;                      /* 0x08 */
    int spray;                      /* 0x0C */
    char trail[0x20];               /* 0x10 */
    int sound;                      /* 0x30 */
} TorpedoVars;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    TorpedoVars *vars;              /* 0x58 */
    char pad_5C[0x14];
    float lifeTime;                 /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE { int handle; } SOUND_ASSET_HANDLE;

extern char D_L17_0022F260[];
extern SOUND_ASSET_HANDLE g_l06rSoundHandle[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char group);
extern void BoatSpray_Reset__FP9BoatSpray(void *spray);
extern void BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(void *trail, const void *config);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC4 *left, VEC4 *up, const VEC3 *forward, const VEC3 *worldUp);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

static __inline__ void Copy(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Sine of an angle between -pi and pi, from its cosine. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    return s;
}

/* Random direction, evenly spread over the unit sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, c, s, r;

    out->z = (float)rand() * 9.3132257e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

void ClankVehicleTorpedo_Fire__FP4VEC3T0P4MobyT2(VEC3 *pos, VEC3 *dir, Moby *target, Moby *owner)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x3E0B6210, 0x3E0B6210, 0, 0);

    if (moby != 0) {
        TorpedoVars *vars = moby->vars;
        VEC3 up;

        vars->target = target;
        vars->owner = owner;
        vars->timer = 0;
        BoatSpray_Reset__FP9BoatSpray(&vars->spray);
        BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(vars->trail, D_L17_0022F260);
        RandomDirection(&up);
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&moby->matrix.row[0], &moby->matrix.row[1], dir, &up);
        Copy(&moby->matrix.row[2], dir);
        Copy(&moby->matrix.row[3], pos);
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->matrix, 0.75f, 0.75f, 0.75f);
        VehicleSection_RegisterDynamicMoby__FP4Moby(moby);
        moby->lifeTime = 100.0f;
        vars->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, GetSound(g_l06rSoundHandle, 38), 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, GetSound(g_l06rSoundHandle, 52), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
}
