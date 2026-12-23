/* CanActivate__11Piggy_Chase -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the nearest enemy to chase; small pigs do so only with the gadget
 * mod installed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct PiggyData {
    char pad_00[0x64];
    int unk_64;                     /* 0x64 */
    Moby *target;                   /* 0x68 */
    int size;                       /* 0x6C */
    unsigned char scripted;         /* 0x70 */
} PiggyData;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    PiggyData *data;                /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Piggy_Chase {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Piggy_Chase;

typedef struct MobyCollResult {
    Moby *moby;                     /* 0x00 */
    float distance;                 /* 0x04 */
} MobyCollResult;

extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern int MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(MobyCollResult *results, int max, const VEC3 *center, float radius, int include, int exclude, int form, int category);

int CanActivate__11Piggy_Chase(const Piggy_Chase *self)
{
    Moby *moby = self->machine->moby;
    PiggyData *data = moby->data;
    MobyCollResult results[32];

    if (data->scripted) {
        return 0;
    }
    if (!GADGET_IsModInstalled__FUiUi(8, 0x13) && data->size < 3) {
        return 0;
    }
    if (MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(results, 32, &moby->pos, 6.0f, 0xC29, 0x801, 2, 0) > 0) {
        data->target = results[0].moby;
        return 1;
    }
    data->target = 0;
    return 0;
}
