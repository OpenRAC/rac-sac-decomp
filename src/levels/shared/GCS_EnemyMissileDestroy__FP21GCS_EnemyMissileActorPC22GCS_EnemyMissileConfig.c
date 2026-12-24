/* GCS_EnemyMissileDestroy__FP21GCS_EnemyMissileActorPC22GCS_EnemyMissileConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys an enemy missile: stops its sound, lets go of its trail, then hides
 * and releases its object.
 */

typedef struct GCSSOUND_Handle {
    char pad_00[0x10];
} GCSSOUND_Handle;

typedef struct GCS_FIRECRACKER_SortedTrailActor GCS_FIRECRACKER_SortedTrailActor;
typedef struct GCS_EnemyMissileConfig GCS_EnemyMissileConfig;

typedef struct ApeObjHook {
    char pad_00[0x10];
    short releaseOffset;            /* 0x10 */
    char pad_12[2];
    void (*release)(void *self);    /* 0x14 */
} ApeObjHook;

typedef struct ApeObj {
    char pad_00[0x0C];
    const ApeObjHook *hook;         /* 0x0C */
} ApeObj;

typedef struct GCS_EnemyMissileActor {
    char pad_00[0x4C];
    GCS_FIRECRACKER_SortedTrailActor *trail; /* 0x4C */
    char pad_50[0x38];
    GCSSOUND_Handle sound;          /* 0x88 */
    ApeObj *object;                 /* 0x98 */
} GCS_EnemyMissileActor;

extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void GCS_FIRECRACKER_ReleaseTrail__FP32GCS_FIRECRACKER_SortedTrailActor(GCS_FIRECRACKER_SortedTrailActor *trail);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

void GCS_EnemyMissileDestroy__FP21GCS_EnemyMissileActorPC22GCS_EnemyMissileConfig(
    GCS_EnemyMissileActor *missile, const GCS_EnemyMissileConfig *config)
{
    GCSSOUND_Stop__FP15GCSSOUND_Handle(&missile->sound);
    GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(&missile->sound);
    if (missile->trail != 0)
        GCS_FIRECRACKER_ReleaseTrail__FP32GCS_FIRECRACKER_SortedTrailActor(missile->trail);
    if (missile->object != 0) {
        SetVisible__6ApeObjbT1(missile->object, 0, 0);
        missile->object->hook->release((char *)missile->object + missile->object->hook->releaseOffset);
    }
}
