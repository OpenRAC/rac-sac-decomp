/* GLOBALVARS_RecordPlayerDeathPosition__FP7MATRIX4P4VEC4s -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends the position, heading, level and cause of a player death to the
 * death log, unless the log is full or the position was just recorded.
 */

typedef struct FloatRef { float value; } FloatRef;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                            /* 0x00 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct DeathRecord {
    float x;                                /* 0x00 */
    float z;                                /* 0x04 */
    float heading;                          /* 0x08 */
    int level;                              /* 0x0C */
    int cause;                              /* 0x10 */
} DeathRecord;

typedef struct GlobalVars {
    char pad_00000[0xECC];
    int level;                              /* 0x00ECC */
    char pad_00ED0[0xE888];
    DeathRecord deaths[256];                /* 0x0F758 */
    unsigned int deathCount;                /* 0x10B58 */
} GlobalVars;

typedef struct GlobalVarsRef { GlobalVars *vars; } GlobalVarsRef;

extern GlobalVarsRef pGV;
extern FloatRef D_L01_00253E7C;
extern FloatRef D_L01_00253E80;
extern FloatRef D_L01_00253E84;

extern float atan2f(float y, float x);


static __inline__ void CopyVector(VEC4 *out, const VEC4 *in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;
    float w = in->w;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

int GLOBALVARS_RecordPlayerDeathPosition__FP7MATRIX4P4VEC4s(MATRIX4 *matrix, VEC4 *forward, short cause)
{
    VEC4 dir;

    if (pGV.vars == 0)
        return 0;
    if (pGV.vars->deathCount >= 256)
        return 0;

    if (D_L01_00253E7C.value == matrix->pos.x
        && D_L01_00253E80.value == matrix->pos.y
        && D_L01_00253E84.value == matrix->pos.z)
        return 0;
    D_L01_00253E7C.value = matrix->pos.x;
    D_L01_00253E80.value = matrix->pos.y;
    D_L01_00253E84.value = matrix->pos.z;

    pGV.vars->deaths[pGV.vars->deathCount].level = pGV.vars->level;
    pGV.vars->deaths[pGV.vars->deathCount].cause = cause;
    pGV.vars->deaths[pGV.vars->deathCount].x = matrix->pos.x;
    pGV.vars->deaths[pGV.vars->deathCount].z = matrix->pos.z;
    CopyVector(&dir, forward);
    pGV.vars->deaths[pGV.vars->deathCount].heading = atan2f(dir.z, dir.x) + 1.57079637f;
    pGV.vars->deathCount++;
    return 1;
}
