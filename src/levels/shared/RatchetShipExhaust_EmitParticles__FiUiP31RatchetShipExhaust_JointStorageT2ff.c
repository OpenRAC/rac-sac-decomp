/* RatchetShipExhaust_EmitParticles__FiUiP31RatchetShipExhaust_JointStorageT2ff -- 748 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps each exhaust joint from its current position toward its target
 * in fixed-length increments, emitting particles at every step.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/RatchetShipExhaust_EmitParticles__FiUiP31RatchetShipExhaust_JointStorageT2f.c.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[8];
    char attachment[0x30];
    VEC3 pos;
    char pad_44[4];
} RatchetShipExhaust_JointStorage;

extern float sqrtf(float);
extern void RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStorageff(int handle, unsigned int index, unsigned int count, RatchetShipExhaust_JointStorage *storage, float scale, float scale2);

static __inline__ void VEC3_Sub(VEC3 *r, const VEC3 *a, const VEC3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ void VEC3_Add(VEC3 *r, const VEC3 *a, const VEC3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static __inline__ float VEC3_Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void VEC3_SetLength(VEC3 *v, float len)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float s;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    s = len / sqrtf(len2);
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

void RatchetShipExhaust_EmitParticles__FiUiP31RatchetShipExhaust_JointStorageT2ff(int handle, unsigned int count, RatchetShipExhaust_JointStorage *target, RatchetShipExhaust_JointStorage *current, float scale, float scale2)
{
    VEC3 step[2];
    float dist[2] = { 0.0f, 0.0f };
    unsigned int i;
    unsigned int k;
    int j;

    for (i = 0; i < count; i++) {
        VEC3_Sub(&step[i], &target[i].pos, &current[i].pos);
        dist[i] = VEC3_Length(&step[i]);
        VEC3_SetLength(&step[i], 0.25f);
    }
    for (j = 0; j < count; j++) {
        RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStorageff(handle, j, count, target, scale, scale2);
    }
    while (dist[0] > 0.5f || dist[1] > 0.5f) {
        for (k = 0; k < count; k++) {
            VEC3_Add(&current[k].pos, &current[k].pos, &step[k]);
            dist[k] = dist[k] - 0.25f;
        }
        for (j = 0; j < 2; j++) {
            RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStorageff(handle, j, count, current, scale, scale2);
        }
    }
}
