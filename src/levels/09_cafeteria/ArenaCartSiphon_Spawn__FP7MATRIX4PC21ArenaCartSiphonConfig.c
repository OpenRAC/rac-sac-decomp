/* ArenaCartSiphon_Spawn__FP7MATRIX4PC21ArenaCartSiphonConfig -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a siphon effect in the first free slot of the pool, unless six are
 * alive already.
 */

typedef struct MATRIX4 MATRIX4;
typedef struct ArenaCartSiphonConfig ArenaCartSiphonConfig;

typedef struct ArenaCartSiphon {
    char pad_00[0x6C];
    int hasEffect;                  /* 0x6C */
    int field_70;
} ArenaCartSiphon;

typedef struct SiphonEffects {
    unsigned int alive;             /* 0x00 */
} SiphonEffects;

extern SiphonEffects D_L09_00294EE4;
extern ArenaCartSiphon D_L09_003D8A98[7];
extern void Spawn__15ArenaCartSiphonP7MATRIX4PC21ArenaCartSiphonConfig(ArenaCartSiphon *self, MATRIX4 *matrix, const ArenaCartSiphonConfig *config);

static __inline__ int IsActive(const ArenaCartSiphon *self)
{
    return self->hasEffect;
}

void ArenaCartSiphon_Spawn__FP7MATRIX4PC21ArenaCartSiphonConfig(MATRIX4 *matrix, const ArenaCartSiphonConfig *config)
{
    unsigned int i;

    if (D_L09_00294EE4.alive < 6) {
        D_L09_00294EE4.alive++;
        for (i = 0; i < 7; i++) {
            if (!IsActive(&D_L09_003D8A98[i])) {
                break;
            }
        }
        if (i != 7) {
            Spawn__15ArenaCartSiphonP7MATRIX4PC21ArenaCartSiphonConfig(&D_L09_003D8A98[i], matrix, config);
        }
    }
}
