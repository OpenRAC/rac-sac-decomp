/* LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a laser bolt actor from the troupe; when the actor emit reports
 * success, initializes the new bolt from the two positions and the
 * troupe's config.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct LASERBOLTBASE_Config LASERBOLTBASE_Config;
typedef struct LASERBOLTBASE_Actor LASERBOLTBASE_Actor;

typedef struct LASERBOLT_Troupe {
    char pad_00[0x1C];
    LASERBOLTBASE_Config *config;   /* 0x1C */
} LASERBOLT_Troupe;

extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *spawned, LASERBOLT_Troupe *troupe, int mode);
extern void LASERBOLTBASE_ActorInit__FP19LASERBOLTBASE_ActorPC4VEC3T1PC20LASERBOLTBASE_ConfigUi(
    LASERBOLTBASE_Actor *actor, const VEC3 *from, const VEC3 *to,
    const LASERBOLTBASE_Config *config, unsigned int flags);

void LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(LASERBOLT_Troupe *self,
    const VEC3 *from, const VEC3 *to, unsigned int flags)
{
    int spawned;
    void *actor;

    actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&spawned, self, 1);
    if (spawned) {
        LASERBOLTBASE_ActorInit__FP19LASERBOLTBASE_ActorPC4VEC3T1PC20LASERBOLTBASE_ConfigUi(
            actor, from, to, self->config, flags);
    }
}
