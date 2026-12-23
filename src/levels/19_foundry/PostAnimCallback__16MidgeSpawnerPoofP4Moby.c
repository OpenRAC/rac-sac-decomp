/* PostAnimCallback__16MidgeSpawnerPoofP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the spawner is poofing, emits a spark at every bone of the moby except
 * the root and notes that the effect was played.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SpawnerContent {
    char pad_00[0x18];
    int unk_18;                     /* 0x18 */
    unsigned char unk_1C;           /* 0x1C */
} SpawnerContent;

typedef struct Moby {
    char pad_00[0x58];
    SpawnerContent *content;        /* 0x58 */
} Moby;

typedef struct MidgeSpawnerPoof {
    char pad_00[0xC];
    Moby *spawner;                  /* 0x0C */
} MidgeSpawnerPoof;

extern unsigned int MOBY_GetBoneCount__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos,
                                                      unsigned int bone, int a, int b);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

void PostAnimCallback__16MidgeSpawnerPoofP4Moby(MidgeSpawnerPoof *self, Moby *moby)
{
    SpawnerContent *content = self->spawner->content;

    if (content->unk_18 != 0) {
        unsigned int count = MOBY_GetBoneCount__FPC4Moby(moby);
        unsigned int i;

        for (i = 1; i < count; i++) {
            VEC3 pos;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, i, 1, 0);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x30, &pos);
        }
        content->unk_1C = 1;
    }
}
