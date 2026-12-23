/* GCSTRAWLER_DamageColliderCallback__FP17GCSWORLD_ColliderPC4VEC3T1PC11GCS_HitInfo -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the trawler owning the collider: knocks it when its balance runs
 * out, and below the health limit blows off the turret and stops the tractor.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCS_HitInfo {
    int unk_00;                             /* 0x00 */
    float damage;                           /* 0x04 */
} GCS_HitInfo;

typedef struct GCSSOUND_Handle {
    char pad_00[0x10];
} GCSSOUND_Handle;

typedef struct PAR_Group {
    char pad_00[0x10];
    unsigned short system;                  /* 0x10 */
    char pad_12[0x16];
} PAR_Group;

typedef struct GCSWORLD_Collider {
    char pad_00[0x10];
} GCSWORLD_Collider;

typedef struct GCSTRAWLER_Config {
    char pad_00[8];
    float criticalHealth;                   /* 0x08 */
} GCSTRAWLER_Config;

typedef struct GCSTRAWLER_Actor {
    char pad_000[0xB];
    unsigned char tractorOn;                /* 0x00B */
    char pad_00C[0x30];
    PAR_Group tractor;                      /* 0x03C */
    char pad_064[0x38];
    VEC3 turretScale;                       /* 0x09C */
    char pad_0A8[0x88];
    VEC3 pos;                               /* 0x130 */
    char pad_13C[0x16C];
    float health;                           /* 0x2A8 */
    char pad_2AC[4];
    float balance;                          /* 0x2B0 */
    char pad_2B4[0x2C];
    unsigned char turretAlive;              /* 0x2E0 */
    char pad_2E1[0x63];
    const GCSTRAWLER_Config *config;        /* 0x344 */
    GCSWORLD_Collider collider;             /* 0x348 */
    char pad_358[0x178];
    GCSSOUND_Handle tractorSound;           /* 0x4D0 */
} GCSTRAWLER_Actor;

#define ACTOR_OF(collider_) \
    ((GCSTRAWLER_Actor *)((char *)(collider_) - (int)&((GCSTRAWLER_Actor *)0)->collider))

extern void GCSTRAWLER_Knock__FP16GCSTRAWLER_ActorPC4VEC3f(GCSTRAWLER_Actor *self, const VEC3 *dir,
                                                           float damage);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id,
                                                                            const VEC3 *pos);
extern void GCSTRAWLER_TurretTransformCreate__Fv(void);
extern void GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(GCSTRAWLER_Actor *self,
                                                            unsigned int piece);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(
    int source, const VEC3 *pos, GCSSOUND_Handle *handle, int loop, int force);
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void GCS_StopTractorClank__Fv(void);
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void GCSTRAWLER_DamageColliderCallback__FP17GCSWORLD_ColliderPC4VEC3T1PC11GCS_HitInfo(
    GCSWORLD_Collider *collider, const VEC3 *pos, const VEC3 *dir, const GCS_HitInfo *hit)
{
    GCSTRAWLER_Actor *self = ACTOR_OF(collider);
    float balance;

    self->health -= hit->damage;
    balance = self->balance - hit->damage * 0.5f;
    if (balance <= 0.0f) {
        GCSTRAWLER_Knock__FP16GCSTRAWLER_ActorPC4VEC3f(self, dir, hit->damage);
        self->balance = 0.0f;
    } else {
        self->balance = balance;
    }
    if (self->health < self->config->criticalHealth) {
        if (self->turretAlive) {
            const VEC3 *center = &self->pos;

            Set(&self->turretScale, 0.001f, 0.001f, 0.001f);
            self->turretAlive = 0;
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(0, center);
            GCSTRAWLER_TurretTransformCreate__Fv();
            GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(self, 2);
            GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(self, 3);
            GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(self, 4);
            GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(self, 7);
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(16, center, 0, 0, 0);
        }
        if (self->tractorOn) {
            PAR_DestroyGroup__FP9PAR_Group(&self->tractor);
            self->tractor.system = 0xFFFF;
            GCS_StopTractorClank__Fv();
            GCSSOUND_Stop__FP15GCSSOUND_Handle(&self->tractorSound);
            self->tractorOn = 0;
        }
    }
}
