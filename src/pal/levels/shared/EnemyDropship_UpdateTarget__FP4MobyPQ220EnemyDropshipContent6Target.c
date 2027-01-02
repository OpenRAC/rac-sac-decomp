/* EnemyDropship_UpdateTarget__FP4MobyPQ220EnemyDropshipContent6Target -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts a drop target down: the robot is created twelve frames before the
 * end, the reticle on the ground changes colour until then. Returns 1 when
 * the time is over.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Target {
    VEC3 pos;                       /* 0x00 */
    VEC3 normal;                    /* 0x0C */
    char reticle[0x28];             /* 0x18 */
    int timer;                      /* 0x40 */
} Target;

extern VEC3 D_L08_00224748;
extern float g_reticle_defaultNormalOffset;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *m, const VEC3 *v);
extern void DropshipHenchbot_Create__FP4MobyPC4VEC3T1(void *dropship, const VEC3 *from,
                                                     const VEC3 *to);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(void *reticle, const VEC3 *pos,
                                                        const VEC3 *normal, float offset,
                                                        unsigned int color);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float Limit(float value, float limit)
{
    return *Min(&limit, &value);
}

int EnemyDropship_UpdateTarget__FP4MobyPQ220EnemyDropshipContent6Target(void *self, Target *target)
{
    unsigned int color;

    if (--target->timer <= 0) {
        return 1;
    }
    if ((float)target->timer == 12.0f) {
        VEC3 from;

        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&from, self, &D_L08_00224748);
        DropshipHenchbot_Create__FP4MobyPC4VEC3T1(self, &from, &target->pos);
    }
    color = COLOR_Lerp__FUiUif(0xFF0000FF, 0xFF00FFFF, Limit((float)target->timer / 12.0f, 1.0f));
    Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(target->reticle, &target->pos, &target->normal,
                                                 g_reticle_defaultNormalOffset, color);
    return 0;
}
