/* ShadowCB__11ApeLevelDefP12TiXmlElement -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the settings of the shadows of the level that was read last: the strength, the far
 * distance, the method, the deviation of the angle and the direction, which is made one unit long.
 */

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

typedef struct TiXmlElement TiXmlElement;

typedef struct ApeLevelDef {
    int unk_000[108];           /* 0x000 */
    signed char hasShadows;     /* 0x1B0 */
    float unk_1B4;              /* 0x1B4 */
    float shadowIntensity;      /* 0x1B8 */
    float farZCull;             /* 0x1BC */
    int shadowAlgorithm;        /* 0x1C0 */
    float angleDeviation;       /* 0x1C4 */
    AVec3 shadowDirection;      /* 0x1D0 */
} ApeLevelDef;

/* "intensity" */
extern const char D_FE_00111C40[];

/* "farZCull" */
extern const char D_FE_00111E50[];

/* "algorithm" */
extern const char D_FE_00111E60[];

/* "ZFail" */
extern const char D_FE_00111E70[];

/* "ZPass" */
extern const char D_FE_00111E78[];

/* "Auto" */
extern const char D_FE_00111E80[];

/* "angle_deviation" */
extern const char D_FE_00111E88[];

/* "vector" */
extern const char D_FE_00111E98[];

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;

extern const AVec3 _10AVec3Const$NEG_UNIT_Y;
extern const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern int QueryFloatAttribute__C12TiXmlElementPCcPff(const TiXmlElement *self, const char *name, float *value, float defaultValue);

extern int QueryVec3Attribute__C12TiXmlElementPCcP5AVec3RC5AVec3(const TiXmlElement *self, const char *name, AVec3 *value,
    const AVec3 *defaultValue);

extern int Stricmp__9ApeStringPCcT1(const char *a, const char *b);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);

static __inline__ void VecNormalize(AVec3 *vec)
{
    __aml__5AVec3f(vec, EeRsqrt(1.0f, VecDot(vec, vec)));
}

int ShadowCB__11ApeLevelDefP12TiXmlElement(const TiXmlElement *element)
{
    ApeLevelDef *level = _11ApeLevelDef$s_lastLevelDef;
    const char *algorithm;

    if (level == 0) {
        return 0;
    }
    QueryFloatAttribute__C12TiXmlElementPCcPff(element, D_FE_00111C40, &level->shadowIntensity, 0.0f);
    QueryFloatAttribute__C12TiXmlElementPCcPff(element, D_FE_00111E50, &level->farZCull, 10.0f);
    algorithm = Attribute__C12TiXmlElementPCc(element, D_FE_00111E60);
    if (Stricmp__9ApeStringPCcT1(algorithm, D_FE_00111E70) == 0) {
        level->shadowAlgorithm = 1;
    }
    if (Stricmp__9ApeStringPCcT1(algorithm, D_FE_00111E78) == 0) {
        level->shadowAlgorithm = 0;
    }
    if (Stricmp__9ApeStringPCcT1(algorithm, D_FE_00111E80) == 0) {
        level->shadowAlgorithm = 2;
    }
    level->hasShadows = 1;
    QueryFloatAttribute__C12TiXmlElementPCcPff(element, D_FE_00111E88, &level->angleDeviation, 0.0f);
    QueryVec3Attribute__C12TiXmlElementPCcP5AVec3RC5AVec3(element, D_FE_00111E98, &level->shadowDirection, &_10AVec3Const$NEG_UNIT_Y);
    VecNormalize(&level->shadowDirection);
    return 1;
}
