/* CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the camera away from a point, fading between the two radii, and
 * records the shake in a free slot or in the one with the least left.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct CameraShake {
    char pad_00[0x1C];
    float unk_1C; /* 0x1C */
    int unk_20;
} CameraShake;

typedef struct CameraShakeState {
    char pad_00[0x28];
    CameraShake shakes[8]; /* 0x028 */
    int count;             /* 0x148 */
} CameraShakeState;

extern unsigned char g_cam_HasBeenUpdated;
extern VEC4 g_cam_worldMat[4];
extern VEC3 D_L01_0031A65C;
extern CameraShakeState g_cs;

extern float sqrtf(float x);
extern int func_L01_017B40(CameraShake *shake, const VEC3 *pos, float inner, float outer, float param_5, float param_6,
                           float param_7);

static __inline__ const VEC4 *CameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? g_cam_worldMat : 0;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void AddForce(const VEC3 *force)
{
    D_L01_0031A65C.x += force->x;
    D_L01_0031A65C.y += force->y;
    D_L01_0031A65C.z += force->z;
}

static __inline__ CameraShake *AllocShake(void)
{
    if (g_cs.count == 8) {
        CameraShake *best = &g_cs.shakes[0];
        int i;

        for (i = 1; i != 8; i++) {
            if (best->unk_1C > g_cs.shakes[i].unk_1C) {
                best = &g_cs.shakes[i];
            }
        }
        return best;
    }
    return &g_cs.shakes[g_cs.count++];
}

void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float inner, float outer, float force, float param_5,
                                              float param_6, float param_7)
{
    const VEC4 *camera = CameraMatrix();

    if (camera != 0) {
        VEC3 delta;
        float distSq;

        Subtract(&delta, &camera[3], pos);
        distSq = LengthSq(&delta);
        if (distSq < outer) {
            VEC3 push;

            if (distSq > inner) {
                force *= 1.0f - (distSq - inner) / (outer - inner);
            }
            if (distSq < 1.00000011e-06f) {
                push.x = 0.0f;
                push.y = force;
                push.z = 0.0f;
            } else {
                float scale = force * (1.0f / sqrtf(distSq));

                push.x = scale * delta.x;
                push.y = scale * delta.y;
                push.z = scale * delta.z;
            }
            AddForce(&push);
        }
        func_L01_017B40(AllocShake(), pos, inner, outer, param_5, param_6, param_7);
    }
}
