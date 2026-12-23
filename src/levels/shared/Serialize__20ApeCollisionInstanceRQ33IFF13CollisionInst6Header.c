/* Serialize__20ApeCollisionInstanceRQ33IFF13CollisionInst6Header -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a collision instance from its file header: name, ids and bind matrix,
 * then finds its definition by hash and hands it to the instance.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec4 {
    VEC3 v;
    u128 q;
} AVec4;

typedef struct AMtx {
    AVec4 row[4];
} AMtx;

/* The original is a C++ class that is always kept in memory (it is passed by reference even
 * where a function takes it by value); the empty tail stands for that and is not a known field. */
typedef struct ApeHashStr {
    unsigned int hash;
    char text[0];
} ApeHashStr;

typedef struct CollisionInstHeader {
    int field_00;               /* 0x00 */
    int field_04;               /* 0x04 */
    char name[0x20];            /* 0x08 */
    ApeHashStr definition;      /* 0x28 */
    VEC3 row[4];                /* 0x2C */
} CollisionInstHeader;

struct ApeIDefBase;
struct ApeLog;

typedef struct ObjectVtable {
    char pad_00[0x20];
    short setDefOffset;         /* 0x20 */
    short pad_22;
    void (*setDef)(void *self, struct ApeIDefBase *def);    /* 0x24 */
} ObjectVtable;

typedef struct ApeCollisionInstance {
    short id;                   /* 0x00 */
    unsigned short objType;     /* 0x02 */
    char pad_04[8];
    const ObjectVtable *vtable; /* 0x0C */
    struct ApeIDefBase *def;    /* 0x10 */
    char pad_14[0xC];
    AMtx bindOffset;            /* 0x20 */
    char pad_60[8];
    unsigned char inWorld;      /* 0x68 */
    char name[0x23];            /* 0x69 */
    int field_8C;               /* 0x8C */
    int field_90;               /* 0x90 */
} ApeCollisionInstance;

extern const char D_FE_00134ED8[];
extern const char D_FE_00134F30[];

extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern struct ApeIDefBase *Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType(const ApeHashStr *name, int type);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);

static __inline__ void SetRow(AVec4 *row, const VEC3 *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    row->v.x = x;
    row->v.y = y;
    row->v.z = z;
}

static __inline__ void SetMatrix(AMtx *m, const VEC3 *a, const VEC3 *b, const VEC3 *c, const VEC3 *d)
{
    AVec4 row0;
    AVec4 row1;
    AVec4 row2;
    AVec4 row3;

    SetRow(&row0, a);
    SetRow(&row1, b);
    SetRow(&row2, c);
    SetRow(&row3, d);
    m->row[0].q = row0.q;
    m->row[1].q = row1.q;
    m->row[2].q = row2.q;
    m->row[3].q = row3.q;
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *m)
{
    u128 a = m->row[0].q;
    u128 b = m->row[1].q;
    u128 c = m->row[2].q;
    u128 d = m->row[3].q;

    out->row[0].q = a;
    out->row[1].q = b;
    out->row[2].q = c;
    out->row[3].q = d;
}

static __inline__ struct ApeIDefBase *FindDef(unsigned int hash, int type)
{
    ApeHashStr name;

    name.hash = hash;
    return Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType(&name, type);
}

void Serialize__20ApeCollisionInstanceRQ33IFF13CollisionInst6Header(ApeCollisionInstance *self, const CollisionInstHeader *header)
{
    AMtx m;
    struct ApeIDefBase *def;

    Strcpy__9ApeStringPcPCc(self->name, header->name);
    self->field_8C = header->field_00;
    self->field_90 = header->field_04;
    SetMatrix(&m, &header->row[0], &header->row[1], &header->row[2], &header->row[3]);
    CopyMatrix(&self->bindOffset, &m);
    def = FindDef(header->definition.hash, self->objType & 0x3F);
    if (def == 0) {
        Printf__6ApeLogPCce("%s(%d) : %s: ", D_FE_00134ED8, 0x2F, D_FE_00134F30);
        Printf_NoIndent__6ApeLogPCce("Definition not found on instance:%s\n", self->name);
    }
    self->vtable->setDef((char *) self + self->vtable->setDefOffset, def);
}
