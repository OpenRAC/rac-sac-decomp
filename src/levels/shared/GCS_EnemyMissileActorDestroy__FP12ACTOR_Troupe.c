/* GCS_EnemyMissileActorDestroy__FP12ACTOR_Troupe -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the enemy missile destroy handler on every 0x9C-byte record of every
 * group of the troupe, passing the troupe's config pointer.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1D3A80.c.
 */

struct GCS_EnemyMissileActor;
struct GCS_EnemyMissileConfig;

extern void GCS_EnemyMissileDestroy__FP21GCS_EnemyMissileActorPC22GCS_EnemyMissileConfig(
    void *record, const void *config);

typedef struct Group {
    struct Group *next_00;
    char pad_04[0xC - 4];
    char *items_0C;
    int count_10;
} Group;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    Group *groups_08;
    char pad_0C[0x24 - 0xC];
    void *config_24;
} ACTOR_Troupe;

void GCS_EnemyMissileActorDestroy__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    Group *g;
    char *p;
    char *end;
    void *config;

    g = self->groups_08;
    config = self->config_24;
    if (g != 0) {
        do {
            p = g->items_0C;
            end = p + g->count_10 * 0x9C;
            do {
                GCS_EnemyMissileDestroy__FP21GCS_EnemyMissileActorPC22GCS_EnemyMissileConfig(p, config);
                p += 0x9C;
            } while (p != end);
            g = g->next_00;
        } while (g != 0);
    }
}
