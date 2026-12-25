/* PostAnimCallback__24KlunkShodowAttackRocketsP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the rocket flames of the posed moby without any extra velocity and moves
 * the rocket sound along with it. One known moby has its own rocket setup.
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

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct ClankRocketData {
    char pad_00[0x18];
} ClankRocketData;

typedef struct ClankRocketConfig ClankRocketConfig;

typedef struct KlunkShodowAttackRockets {
    char pad_00[0x10];
    ClankRocketData rockets;        /* 0x10 */
    unsigned int sound;             /* 0x28 */
} KlunkShodowAttackRockets;

extern Moby *D_L30_0025D8B4;
extern const ClankRocketConfig D_L30_0029CE38;
extern const ClankRocketConfig D_L30_0029CE58;

extern void *memset(void *dst, int value, unsigned int size);
extern void CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(
    Moby *moby, VEC4 *velocity, ClankRocketData *data, const ClankRocketConfig *config);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PostAnimCallback__24KlunkShodowAttackRocketsP4Moby(KlunkShodowAttackRockets *self, Moby *moby)
{
    VEC4 velocity;
    VEC3 pos;

    memset(&velocity, 0, sizeof(velocity));
    if (moby == D_L30_0025D8B4)
        CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(
            moby, &velocity, &self->rockets, &D_L30_0029CE38);
    else
        CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(
            moby, &velocity, &self->rockets, &D_L30_0029CE58);
    Copy(&pos, &moby->pos);
    SOUND_SetPosition__FUiPC4VEC3(self->sound, &pos);
}
