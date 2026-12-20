/* CAMDRIVER_Teleport__FPC4VEC3 -- 952 bytes. LEVEL1.REL 0x016F70 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x398; 1 of 238 words differ.
 * Only the loop-continuation compare differs: the compiled code uses an
 * unsigned set-less-than where retail uses the signed form. Everything else
 * matches, so this is an instruction-selection mismatch caused by comparing
 * pointers (unsigned) rather than something signed.
 *
 * Adds a teleport offset to every stored camera position in the global
 * camera state, including a 128-entry array of 0x30-byte entries, so the
 * camera follows a teleported target.
 *
 * Reopen with an integer index loop over the array (signed counter compared
 * to 128), or with a signed end value, since a pointer comparison always
 * produces the unsigned compare; the count-down form was already tried.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    char pad_0C[0x24];
} CamEntry;

typedef struct {
    Vec3 p000;              /* 0x000 */
    char pad_0C[0x130];
    Vec3 p13C;              /* 0x13C */
    Vec3 p148;              /* 0x148 */
    Vec3 p154;              /* 0x154 */
    char pad_160[0x8];
    Vec3 p168;              /* 0x168 */
    char pad_174[0x90];
    Vec3 p204;              /* 0x204 */
    char pad_210[0x14];
    Vec3 p224;              /* 0x224 */
    char pad_230[0x90];
    Vec3 p2C0;              /* 0x2C0 */
    char pad_2CC[0x94];
    Vec3 p360;              /* 0x360 */
    char pad_36C[0x24];
    Vec3 p390;              /* 0x390 */
    char pad_39C[0x14];
    Vec3 p3B0;              /* 0x3B0 */
    Vec3 p3BC;              /* 0x3BC */
    char pad_3C8[0x18];
    Vec3 p3E0;              /* 0x3E0 */
    char pad_3EC[0x24];
    Vec3 p410;              /* 0x410 */
    char pad_41C[0x14];
    Vec3 p430;              /* 0x430 */
    Vec3 p43C;              /* 0x43C */
    char pad_448[0x48];
    CamEntry arr[128];          /* 0x490 */
} CamState;

extern CamState D_L01_002D5BD0;

static inline void AddVec(Vec3 *a, const Vec3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void CAMDRIVER_Teleport__FPC4VEC3(const Vec3 *d)
{
    CamState *c = &D_L01_002D5BD0;
    CamEntry *p;

    AddVec(&c->p000, d);
    AddVec(&c->p148, d);
    AddVec(&c->p13C, d);
    AddVec(&c->p154, d);
    AddVec(&c->p168, d);
    AddVec(&c->p204, d);
    AddVec(&c->p224, d);
    AddVec(&c->p2C0, d);
    AddVec(&c->p360, d);
    AddVec(&c->p390, d);
    AddVec(&c->p3B0, d);
    AddVec(&c->p3BC, d);
    AddVec(&c->p3E0, d);
    AddVec(&c->p410, d);
    AddVec(&c->p430, d);
    AddVec(&c->p43C, d);
    p = c->arr;
    do {
        AddVec(&p->pos, d);
        p++;
    } while (p < c->arr + 128);
}
