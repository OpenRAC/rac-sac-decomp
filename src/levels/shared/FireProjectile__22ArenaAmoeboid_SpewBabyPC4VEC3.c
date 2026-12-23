/* FireProjectile__22ArenaAmoeboid_SpewBabyPC4VEC3 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spits a small amoeboid out of the mouth of this one and adapts its experience
 * points to the running challenge.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Navigate Navigate;
typedef struct Moby Moby;

typedef struct ArenaAmoeboidData {
    char pad_00[0x20];
    Moby *controller;               /* 0x20 */
    char pad_24[0x7C];
    int size;                       /* 0xA0 */
} ArenaAmoeboidData;

struct Moby {
    char pad_00[0x54];
    Navigate *navigate;             /* 0x54 */
    ArenaAmoeboidData *data;        /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaAmoeboid_SpewBaby {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x18];
    VEC3 velocity;                  /* 0x20 */
} ArenaAmoeboid_SpewBaby;

extern const VEC3 D_L03_002D4408[];

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *m, const VEC3 *v);
extern Moby *ArenaAmoeboidSmall_Spew__FP4MobyPC4VEC3T1P8NavigateT0(Moby *parent, const VEC3 *pos, const VEC3 *velocity, Navigate *navigate, Moby *controller);
extern void Arena_ReCalcXPForChallenge_SpawnMoby__FP4Moby(Moby *moby);

void FireProjectile__22ArenaAmoeboid_SpewBabyPC4VEC3(ArenaAmoeboid_SpewBaby *self, const VEC3 *target)
{
    Moby *moby = self->machine->moby;
    ArenaAmoeboidData *data = moby->data;
    Navigate *navigate = moby->navigate;
    VEC3 pos;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, moby, &D_L03_002D4408[data->size]);
    Arena_ReCalcXPForChallenge_SpawnMoby__FP4Moby(
        ArenaAmoeboidSmall_Spew__FP4MobyPC4VEC3T1P8NavigateT0(moby, &pos, &self->velocity, navigate, data->controller));
}
