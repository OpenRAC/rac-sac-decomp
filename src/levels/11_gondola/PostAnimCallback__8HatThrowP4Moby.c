/* PostAnimCallback__8HatThrowP4Moby -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the two hats from the hand bone once the throw animation is a
 * third of the way through.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct JackState {
    char pad_000[0x120];
    int action; /* 0x120 */
} JackState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase; /* 0x46 */
    char pad_47[0x11];
    JackState *state;    /* 0x58 */
} Moby;

extern int D_L11_00284EAC;
extern float g_FudgeOffFloor;
extern int D_L11_002C5BB8[];

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern int JackHat_Launch__FP4MobyPC4VEC3T0ff15JackHatThrowDiri(Moby *owner, const VEC3 *pos, Moby *target, float speed, float scale, int direction, int count);

void PostAnimCallback__8HatThrowP4Moby(void *self, Moby *moby)
{
    JackState *state = moby->state;

    if (moby->phase == 0 && state->action == 10 && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 1.0f / 3.0f) {
        VEC3 pos;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, 42, 1, 0);
        pos.y += g_FudgeOffFloor;
        JackHat_Launch__FP4MobyPC4VEC3T0ff15JackHatThrowDiri(moby, &pos, 0, 1.5f, 1.0f, 0, D_L11_002C5BB8[D_L11_00284EAC]);
        JackHat_Launch__FP4MobyPC4VEC3T0ff15JackHatThrowDiri(moby, &pos, 0, 1.5f, 1.0f, 2, D_L11_002C5BB8[D_L11_00284EAC]);
        moby->phase = 1;
    }
}
