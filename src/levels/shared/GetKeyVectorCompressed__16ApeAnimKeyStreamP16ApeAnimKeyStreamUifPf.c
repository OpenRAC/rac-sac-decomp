/* GetKeyVectorCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the value of a stream of vectors at a time, between two of its keys, and returns
 * the second key. The keys can have a stream of smaller ones between them, whose value is
 * then added. The time is limited to that of the last key. The fourth components of the two key
 * vectors are never set; that of the first one is copied to the result and takes part in the
 * sum. The retail code also stores the time since the first key, the blended vector and the sum
 * on the stack and does not read them again.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* a + (b - a) * t for three components; the last one stays that of a. */
static __inline__ vfreg EeVuLerp(vfreg a, vfreg b, float t)
{
    __asm__ __volatile__("mfc1 $8,%2\n\tqmtc2.ni $8,$vf8\n\tvadda.xyz ACC,%0,$vf0\n\tvmsubax.xyz ACC,%0,$vf8x\n\tvmaddx.xyz %0,%1,$vf8x"
        : "=j"(a) : "j"(b), "f"(t), "0"(a) : "$8", "$vf8");
    return a;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

/* The assignments: the result is built in a temporary, then copied to out. */
static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct ApeAnimKeyStream {
    int unk_00[4];              /* 0x00 */
    unsigned int count;         /* 0x10 */
    void *keys;                 /* 0x14 */
    int unk_18;                 /* 0x18 */
} ApeAnimKeyStream;

typedef struct Key {
    unsigned short frame;       /* 0x00: thirtieths of a second */
    unsigned char unk_02;       /* 0x02 */
    unsigned char subkeys;      /* 0x03 */
    float x;                    /* 0x04 */
    float y;                    /* 0x08 */
    float z;                    /* 0x0C */
} Key;

typedef struct SmallKey {
    unsigned short frame;       /* 0x00 */
    unsigned short x;           /* 0x02 */
    unsigned short y;           /* 0x04 */
    unsigned short z;           /* 0x06 */
} SmallKey;

static __inline__ float KeyTime(const Key *key)
{
    return key->frame * 0.033333f;
}

/* Finds the keys around the time, going back or forward from the given key, and the
   fraction of the way from the first to the second. */
static __inline__ unsigned int FindKey(const ApeAnimKeyStream *self, const Key *keys, unsigned int key, float *time, float *elapsed, float *fraction)
{
    for (;;) {
        if (key != 0 && *time < KeyTime(&keys[key])) {
            key--;
        } else {
            break;
        }
    }
    for (;;) {
        if (key < self->count - 1 && *time >= KeyTime(&keys[key])) {
            key++;
        } else {
            break;
        }
    }
    if (KeyTime(&keys[key]) < *time) {
        *time = KeyTime(&keys[key]);
    }
    *elapsed = *time - KeyTime(&keys[key - 1]);
    *fraction = *elapsed / (KeyTime(&keys[key]) - KeyTime(&keys[key - 1]));
    return key;
}

static __inline__ void VecSet(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VecLerp(AVec3 *out, const AVec3 *a, const AVec3 *b, float t)
{
    AVec3 result;

    EeVuStore(&result, EeVuLerp(EeVuLoad(a), EeVuLoad(b), t));
    VecCopy(out, &result);
}

static __inline__ void GetKeyValue(AVec3 *out, const Key *key)
{
    VecSet(out, key->x, key->y, key->z);
}

extern void *memset(void *out, int value, unsigned long size);

extern unsigned int GetKeyVectorCompressedSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(const ApeAnimKeyStream *self,
    unsigned int key, float time, AVec3 *out);

unsigned int GetKeyVectorCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(const ApeAnimKeyStream *self, unsigned int key, float time, AVec3 *out)
{
    ApeAnimKeyStream small;
    const Key *keys;
    const SmallKey *smallKeys;
    unsigned int subkeys;
    AVec3 a;
    AVec3 b;
    float elapsed;
    float fraction;

    memset(&small, 0, sizeof(small));
    keys = self->keys;
    smallKeys = (const SmallKey *)&keys[self->count];
    key = FindKey(self, keys, key, &time, &elapsed, &fraction);
    GetKeyValue(&a, &keys[key - 1]);
    GetKeyValue(&b, &keys[key]);
    VecLerp(out, &a, &b, fraction);
    small.keys = (void *)&smallKeys[key];
    subkeys = keys[key - 1].subkeys;
    small.count = subkeys + 1;
    if (subkeys >= 2) {
        AVec3 offset;

        GetKeyVectorCompressedSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(&small, 0,
            fraction * (KeyTime(&keys[key]) - KeyTime(&keys[key - 1])), &offset);
        VecSetSum(out, &offset, out);
    }
    return key;
}
