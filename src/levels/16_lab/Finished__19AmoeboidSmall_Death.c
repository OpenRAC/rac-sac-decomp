/* Finished__19AmoeboidSmall_Death -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Credits the parent Amoeboid with the booed count, then explodes this
 * small amoeboid.
 */

struct Moby;
struct AmoeboidParent;
struct Amoeboid;
struct AmoeboidSmall_Death;
struct AmoeboidSmall_DeathData;

extern void Amoeboid_BooParrent__FP4Moby(struct Moby *moby);
extern void AmoeboidSmall_Explode__FP4Moby(struct Moby *moby);

struct Moby {
    char pad_00[0x10];
};

struct AmoeboidParent {
    char pad_00[0x228];
    struct Moby *f_228;             /* 0x228 */
};

struct Amoeboid {
    char pad_00[0x58];
    struct AmoeboidParent *f_58;    /* 0x58 */
};

struct AmoeboidSmall_DeathData {
    char pad_00[0x10];
    struct Amoeboid *f_10;          /* 0x10 amoeboid moby */
};

struct AmoeboidSmall_Death {
    char pad_00[4];
    struct AmoeboidSmall_DeathData *f_04;   /* 0x04 data block */
};

int Finished__19AmoeboidSmall_Death(struct AmoeboidSmall_Death *self)
{
    struct AmoeboidSmall_DeathData *data = self->f_04;
    struct Amoeboid *amoeboid = data->f_10;

    Amoeboid_BooParrent__FP4Moby(amoeboid->f_58->f_228);
    AmoeboidSmall_Explode__FP4Moby((struct Moby *)amoeboid);
    return 0;
}
