/* HUDHEALTHBAR_AddEntity__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reserves a free health bar and returns its index, or -1 when all are used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct HealthBarEntity {
    float health;                   /* 0x00 */
    float maxHealth;                /* 0x04 */
    VEC3 pos;                       /* 0x08 */
    float alpha;                    /* 0x14 */
    int timer;                      /* 0x18: frames left before fading out */
    unsigned char used;             /* 0x1C */
} HealthBarEntity;

extern HealthBarEntity D_FE_001BEB38[8];

unsigned int HUDHEALTHBAR_AddEntity__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (!D_FE_001BEB38[i].used) {
            D_FE_001BEB38[i].used = 1;
            return i;
        }
    }
    return 0xFFFFFFFF;
}
