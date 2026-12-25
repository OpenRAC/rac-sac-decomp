/* KABOOM_Emit__FP19KABOOM_SortedTroupePC4VEC3 -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a KABOOM particle at the given position with the first parameter of its
 * troupe and four random numbers between 0 and 1.
 *
 * Adapted from rac-sac-decomp src/levels/shared/KABOOM_Emit__FP19KABOOM_SortedTroupePC4VEC3T1f.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct KABOOM_Params {
    float field_00;                 /* 0x00 */
} KABOOM_Params;

typedef struct KABOOM_SortedTroupe {
    char pad_00[0x2C];
    KABOOM_Params *params;          /* 0x2C */
} KABOOM_SortedTroupe;

typedef struct KABOOM_Actor {
    char pad_00[4];
    VEC3 pos;                       /* 0x04 */
    float field_10;                 /* 0x10 */
    float random_14;                /* 0x14 */
    float random_18;                /* 0x18 */
    float random_1C;                /* 0x1C */
    float random_20;                /* 0x20 */
} KABOOM_Actor;

extern int rand(void);
extern KABOOM_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, KABOOM_SortedTroupe *troupe, int wanted);

void KABOOM_Emit__FP19KABOOM_SortedTroupePC4VEC3(KABOOM_SortedTroupe *self, const VEC3 *pos)
{
    int count;
    KABOOM_Actor *actor;
    KABOOM_Params *params;

    actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, self, 1);
    if (count == 0) {
        return;
    }
    params = self->params;
    actor->pos = *pos;
    actor->field_10 = params->field_00;
    actor->random_14 = (float)rand() * 4.6566128730773926e-10f;
    actor->random_18 = (float)rand() * 4.6566128730773926e-10f;
    actor->random_1C = (float)rand() * 4.6566128730773926e-10f;
    actor->random_20 = (float)rand() * 4.6566128730773926e-10f;
}
