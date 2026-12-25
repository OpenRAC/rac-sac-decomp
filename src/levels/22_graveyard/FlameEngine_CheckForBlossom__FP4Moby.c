/* FlameEngine_CheckForBlossom__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a moby of the blossom type that plays animation 1 or 2 inside the
 * engine's trigger; if one is found the engine stops and is hidden.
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

typedef struct Trigger Trigger;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct FlameEngineParams *params;   /* 0x54 */
    struct FlameEngineState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[0xA];
} Moby;

typedef struct FlameEngineParams {
    char pad_00[0x10];
    Trigger *trigger;               /* 0x10 */
} FlameEngineParams;

typedef struct FlameEngineState {
    char pad_00[0x8C];
    unsigned char blossomed;        /* 0x8C */
} FlameEngineState;

/* One end of a range of mobys. */
typedef struct MobyBound {
    Moby *moby;                     /* 0x00 */
} MobyBound;

extern MobyBound D_L22_0027C3E4;
extern MobyBound D_L22_0027C3E8;
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

static __inline__ int PlaysAnim1Or2(const Moby *moby)
{
    int anim = MOBY_GetMobyAnim__FPC4Moby(moby);

    return anim == 1 || anim == 2;
}

int FlameEngine_CheckForBlossom__FP4Moby(Moby *self)
{
    FlameEngineParams *params = self->params;
    FlameEngineState *state = self->state;
    Moby *blossom;

    for (blossom = D_L22_0027C3E4.moby; blossom != D_L22_0027C3E8.moby; blossom++) {
        if ((blossom->flags & 1) && PlaysAnim1Or2(blossom) && params->trigger != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(
                params->trigger, (const VEC3 *)&blossom->matrix.row[3])) {
            state->blossomed = 1;
            self->mode = 1;
            self->drawFlags = 0;
            return 1;
        }
    }
    return 0;
}
