/* Initialize__9ApeObjMgr -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the shared unit animation matrix to identity with unit scale.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

struct AMtx {
    u128 row[4];                /* 0x00 */
};

struct ApeAnimMtx {
    struct AMtx mtx;            /* 0x00 */
    u128 scale;                 /* 0x40 */
};

extern struct ApeAnimMtx _6ApeObj$s_unitAnimMtx;
extern const u128 _10AVec3Const$ONE;
extern const struct AMtx _9AMtxConst$IDENTITY;

/* Placement new of the matrix pair: the constructor runs only for a non-null address. */
static __inline__ struct ApeAnimMtx *Construct(struct ApeAnimMtx *m)
{
    if (m != 0) {
        m->mtx.row[0] = _9AMtxConst$IDENTITY.row[0];
        m->mtx.row[1] = _9AMtxConst$IDENTITY.row[1];
        m->mtx.row[2] = _9AMtxConst$IDENTITY.row[2];
        m->mtx.row[3] = _9AMtxConst$IDENTITY.row[3];
        m->scale = _10AVec3Const$ONE;
    }
    return m;
}

void Initialize__9ApeObjMgr(void)
{
    Construct(&_6ApeObj$s_unitAnimMtx);
}
