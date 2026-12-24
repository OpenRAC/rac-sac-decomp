/* Level08Turret_Term__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the turret's explosion, takes the turret out of the world grid and, if it
 * was killed, keeps it from coming back after a checkpoint.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct TurretVars {
    char pad_00[8];
    WorldGridTransientLink link;                /* 0x08 */
} TurretVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                                   /* 0x30 */
    char pad_3C[0x1C];
    TurretVars *vars;                           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                         /* 0x64 */
} Moby;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ void RemoveLink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

void Level08Turret_Term__FP4Moby(Moby *self)
{
    TurretVars *vars = self->vars;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &self->pos);
    RemoveLink(&vars->link);
    if (self->flags & 8) {
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
}
