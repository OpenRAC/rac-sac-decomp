/* PostAnimCallback__11ArenaPorkedP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the pig that replaces the enemy is no longer alive, emits an explosion on every
 * bone of the enemy, resets the enemy through its class callback and marks the state as
 * finished.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct MobyClass {
    char pad_00[0x28];
    void (*update)(Moby *moby); /* 0x28 */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info; /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type; /* 0x40 */
    char pad_44[0x20];
    unsigned int flags; /* 0x64 */
};

typedef struct PorkedData {
    Moby *pig;          /* 0x00 */
    unsigned char done; /* 0x04 */
} PorkedData;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    PorkedData *data; /* 0x0C */
} ArenaStateMachine;

typedef struct ArenaPorked {
    int unk_00;
    ArenaStateMachine *machine; /* 0x04 */
} ArenaPorked;

extern unsigned int MOBY_GetBoneCount__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern void KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

void PostAnimCallback__11ArenaPorkedP4Moby(ArenaPorked *self, Moby *moby)
{
    PorkedData *data = self->machine->data;

    if (data->pig == 0 || (data->pig->flags & 0xF) != 1) {
        unsigned int count = MOBY_GetBoneCount__FPC4Moby(moby);
        unsigned int i;

        for (i = 1; i < count; i++) {
            VEC3 pos;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, i, 1, 0);
            KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(3, &pos);
        }
        moby->type->info->update(moby);
        data->done = 1;
    }
}
