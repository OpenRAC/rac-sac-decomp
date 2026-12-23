/* GooShrapnel_OnBounceFP__FP17LWSHRAPNEL_TroupePC4VEC3T1 -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shrapnel bounce callback: spawns a goo splash at the bounce position, with the
 * orientation of the identity matrix.
 */

typedef struct LWSHRAPNEL_Troupe LWSHRAPNEL_Troupe;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct MATRIX4;
extern const struct MATRIX4 g_identityMatrix;
extern char D_L27_002431C0[];
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(struct MATRIX4 *mtx, const void *cfg);

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

static __inline__ void SetPosition(MATRIX4 *out, float x, float y, float z)
{
    out->row[3].x = x;
    out->row[3].y = y;
    out->row[3].z = z;
}

void GooShrapnel_OnBounceFP__FP17LWSHRAPNEL_TroupePC4VEC3T1(LWSHRAPNEL_Troupe *self, const VEC3 *pos, const VEC3 *normal)
{
    MATRIX4 matrix;

    matrix.row[2].x = g_identityMatrix.row[2].x;
    matrix.row[2].y = g_identityMatrix.row[2].y;
    matrix.row[2].z = g_identityMatrix.row[2].z;
    matrix.row[2].w = g_identityMatrix.row[2].w;
    matrix.row[0].x = g_identityMatrix.row[0].x;
    matrix.row[0].y = g_identityMatrix.row[0].y;
    matrix.row[0].z = g_identityMatrix.row[0].z;
    matrix.row[0].w = g_identityMatrix.row[0].w;
    matrix.row[1].x = g_identityMatrix.row[1].x;
    matrix.row[1].y = g_identityMatrix.row[1].y;
    matrix.row[1].z = g_identityMatrix.row[1].z;
    matrix.row[1].w = g_identityMatrix.row[1].w;
    matrix.row[3].w = g_identityMatrix.row[3].w;
    SetPosition(&matrix, pos->x, pos->y, pos->z);
    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(&matrix, D_L27_002431C0);
}

