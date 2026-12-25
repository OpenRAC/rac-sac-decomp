/* ClankSnowboard_PushSphere__FP4MobyPC4VEC3 -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes every skier near a point of the snowboard aside; the skiers are told
 * whether the board is moving forward. The result of the position lookup and the
 * section number it gives back are not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Moby;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct SnowboardState {
    char pad_000[0x1E];
    unsigned char onGround;     /* 0x01E */
    char pad_01F[0x31];
    float fallSpeed;            /* 0x050 */
    char pad_054[0x20];
    unsigned int vehicleFlags;  /* 0x074 */
    char pad_078[0x7C];
    float speed;                /* 0x0F4 */
    char pad_0F8[0x64];
    int anim;                   /* 0x15C */
    VEC2 mix;                   /* 0x160 */
    float mixSpeed;             /* 0x168 */
    int flags;                  /* 0x16C */
    int ammo;                   /* 0x170 */
} SnowboardState;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    SnowboardState *state;      /* 0x58 */
} Moby;

extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *section, Moby **moby);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **found, int max, const VEC3 *pos, float radius, int form, int type, int ignore, int category);
extern void Skier_Push__FP4Mobyb(Moby *skier, int forward);

void ClankSnowboard_PushSphere__FP4MobyPC4VEC3(Moby *moby, const VEC3 *point)
{
    SnowboardState *state = moby->state;
    VEC3 pos;
    Moby *found[32];
    int section;
    int count;
    int i;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&pos, point, &section, 0);
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, &pos, 0.3f, 0x69, 1, 2, 1);
    for (i = 0; i < count; i++) {
        if (found[i]->type->id == 0x82A4A0ED) {
            Skier_Push__FP4Mobyb(found[i], state->speed > 0.0f);
        }
    }
}
