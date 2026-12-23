/* HUDHEALTHBAR_RefreshEntity__FUiffPC4VEC3Uc -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the health, position and display time of a health bar.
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

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }

void HUDHEALTHBAR_RefreshEntity__FUiffPC4VEC3Uc(unsigned int index, float health, float maxHealth, const VEC3 *pos, unsigned char time)
{
    D_FE_001BEB38[index].health = health;
    D_FE_001BEB38[index].maxHealth = maxHealth;
    Vec3Copy(&D_FE_001BEB38[index].pos, pos);
    D_FE_001BEB38[index].timer = time;
}
