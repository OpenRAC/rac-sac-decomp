/* HUD3DHEALTHBAR_Add__FPC4VEC3fff -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the first free floating health bar, places it and fades it in. Returns its
 * index, or 0xFFFFFFFF if all are in use.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct HealthBar3D {
    VEC3 pos;                       /* 0x00 */
    float alpha;                    /* 0x0C */
    float targetAlpha;              /* 0x10 */
    int state;                      /* 0x14 */
    float value;                    /* 0x18 */
    float maximum;                  /* 0x1C */
    float timeLeft;                 /* 0x20 */
    float duration;                 /* 0x24 */
} HealthBar3D;

extern HealthBar3D D_L01_003AA710[8];

unsigned int HUD3DHEALTHBAR_Add__FPC4VEC3fff(const VEC3 *pos, float value, float maximum, float duration)
{
    HealthBar3D *bar;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        bar = &D_L01_003AA710[i];
        if (bar->state == 0) {
            bar->pos.x = pos->x;
            bar->pos.y = pos->y;
            bar->pos.z = pos->z;
            bar->value = value;
            bar->maximum = maximum;
            bar->state = 2;
            bar->targetAlpha = 0.8f;
            bar->alpha = 0.0f;
            bar->timeLeft = 0.0f;
            bar->duration = duration;
            return i;
        }
    }
    return 0xFFFFFFFF;
}
