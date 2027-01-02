/* HUDHEALTHBAR_Update__Fv -- 188 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fades the used health bars in while their time runs, then out.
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

static __inline__ const float *ClampRef(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

static __inline__ float Clamp(const float *v, float lo, float hi) { return *ClampRef(v, &lo, &hi); }

void HUDHEALTHBAR_Update__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (D_FE_001BEB38[i].used) {
            if (D_FE_001BEB38[i].timer != 0) {
                D_FE_001BEB38[i].timer--;
                D_FE_001BEB38[i].alpha += 1.0f / 50.0f;
            } else {
                D_FE_001BEB38[i].alpha -= 1.0f / 50.0f;
            }
            D_FE_001BEB38[i].alpha = Clamp(&D_FE_001BEB38[i].alpha, 0.0f, 1.0f);
        }
    }
}
