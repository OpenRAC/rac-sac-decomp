/* PlasmaWhip_UpdateGroundPound__FP4MobyPC4VEC3 -- 604 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shakes the camera once when the player pounds the ground with the whip and,
 * with one of its mods installed, sends a line of fire out from its tip. The retail
 * code copies the height of both end points before it overwrites it with the ground height.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x0 */
    unsigned int word_04;           /* 0x4 */
} SOUND_ASSET_HANDLE;

typedef struct PLAYER {
    char pad_000[0x1D8];
    float groundHeight;             /* 0x1D8 */
    char pad_1DC[0x8D8];
    short stateId;                  /* 0xAB4 */
} PLAYER;

typedef struct LinePoint {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0xC];
} LinePoint;

typedef struct WhipState {
    PLAYER *player;                 /* 0x000 */
    unsigned char pounded : 1;      /* 0x004 */
    unsigned int firePending : 1;
    unsigned int unk_04_2 : 30;
    char pad_008[0x60];
    VEC3 tip;                       /* 0x068 */
    LinePoint points[18];           /* 0x074 */
} WhipState;

typedef struct Moby {
    char pad_00[0x58];
    WhipState *state;               /* 0x58 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L03_003DA748;

extern float sqrtf(float x);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(const VEC3 *impulse);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void FireLine_Spawn__FPC4VEC3T0RC18SOUND_ASSET_HANDLEi(const VEC3 *from, const VEC3 *to, const SOUND_ASSET_HANDLE *sound, int level);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void ShakeCamera(const VEC3 *direction, float strength)
{
    VEC3 impulse;

    Scale(&impulse, direction, strength);
    CAMSHAKE_VelocityImpulse__FPC4VEC3(&impulse);
}

static __inline__ unsigned char HasPounded(const WhipState *state)
{
    return state->pounded;
}

/* Difference of two points on the ground plane. */
static __inline__ void SubFlat(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

/* Scales v to the given length and returns its former length, 0 when it is too short. */
static __inline__ float SetLength2(VEC2 *v, float newLength)
{
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = newLength / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

void PlasmaWhip_UpdateGroundPound__FP4MobyPC4VEC3(Moby *self, const VEC3 *direction)
{
    WhipState *state = self->state;

    if (state->player->stateId == 0x4C) {
        if (!HasPounded(state)) {
            ShakeCamera(direction, 50.0f);
            state->pounded = 1;
            state->firePending = GADGET_IsModInstalled__FUiUi(7, 0x10);
        }
        if (state->firePending && MOBY_GetMobyAnimTime__FPC4Moby(self) >= 0.1f) {
            VEC3 from;
            VEC3 to;
            VEC2 away;
            float length;

            state->firePending = 0;
            Copy(&from, &state->tip);
            from.y = g_pActivePlayer->groundHeight;
            Copy(&to, &state->points[17].pos);
            to.y = from.y;
            SubFlat(&away, &to, &from);
            length = SetLength2(&away, 1.0f) + 3.0f;
            to.x = from.x + away.x * length;
            to.z = from.z + away.y * length;
            FireLine_Spawn__FPC4VEC3T0RC18SOUND_ASSET_HANDLEi(&from, &to, &D_L03_003DA748, GADGET_GetCurrentPowerLevel__FUi(7));
        }
    } else if (HasPounded(state)) {
        state->pounded = 0;
    }
}
