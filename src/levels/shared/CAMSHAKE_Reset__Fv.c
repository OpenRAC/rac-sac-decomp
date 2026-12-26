/* CAMSHAKE_Reset__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the camera shake: no shake sources, no offset, no velocity and a scale of one. Then
 * prepares the coefficients of the spring again.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CamShake {
    VEC3 offset;                    /* 0x000 */
    VEC3 velocity;                  /* 0x00C */
    char pad_018[0x130];
    int count;                      /* 0x148 */
    float scale;                    /* 0x14C */
} CamShake;

extern CamShake g_cs;
extern void func_L01_017B00(void);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void CAMSHAKE_Reset__Fv(void)
{
    g_cs.count = 0;
    Set(&g_cs.offset, 0.0f, 0.0f, 0.0f);
    g_cs.scale = 1.0f;
    Set(&g_cs.velocity, 0.0f, 0.0f, 0.0f);
    func_L01_017B00();
}
