/* FindLocalLights__11ApeInstance -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives an instance the lights that reach it. The lights that are switched on,
 * share a group with the instance and whose sphere of influence touches it are
 * kept in a list sorted by distance, twelve at most; the nearest ones fill the
 * free places of the instance's light set and the places left over are
 * cleared. The first call writes a reminder of unfinished work in the log.
 * The retail code also copies the vector to each light without reading the copy.
 */

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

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

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

typedef struct Sphere {
    float x, y, z;
    float radius;                           /* 0x0C */
} __attribute__((aligned(16))) Sphere;

typedef struct LightSet {
    char pad_00[2];
    unsigned char count;                    /* 0x02 */
    unsigned char fixedCount;               /* 0x03 */
    char pad_04[8];
    struct ApeInstance *light[4];           /* 0x0C */
} LightSet;

typedef struct ApeInstance {
    char pad_00[0x80];
    AVec3 position;                         /* 0x80 */
    char pad_90[0x10];
    unsigned long flags;                    /* 0xA0, bit 32: switched on */
    char pad_A8[0x28];
    Sphere sphere;                          /* 0xD0 */
    char pad_E0[0x30];
    LightSet *lights;                       /* 0x110 */
    int groups;                             /* 0x114 */
} ApeInstance;

typedef struct LightInRange {
    ApeInstance *light;                     /* 0x00 */
    float distance;                         /* 0x04 */
} LightInRange;

typedef struct LightNode {
    struct LightNode *next;                 /* 0x00 */
    struct LightNode *prev;                 /* 0x04 */
    LightInRange value;                     /* 0x08 */
} LightNode;

typedef struct LightList {
    LightNode *head;                        /* 0x00 */
    LightNode *tail;                        /* 0x04 */
    int count;                              /* 0x08 */
} LightList;

typedef struct InstanceArray {
    ApeInstance **items;                    /* 0x00 */
    unsigned short count;                   /* 0x04 */
} InstanceArray;

extern char D_FE_0024868C;
extern InstanceArray D_FE_00251730;
extern LightNode D_FE_00251748[12];
extern LightList D_FE_00251808;
extern const char D_FE_00133E28[];
extern const char D_FE_00134D48[];
extern const char D_FE_00134E18[];
extern const char D_FE_00134E40[];
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void InsertBefore__8ApeLListP12ApeLListNodeT1(LightList *self, LightNode *node, LightNode *place);

static __inline__ void Subtract(AVec3 *out, const void *a, const void *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ float LengthSquared(const AVec3 *a)
{
    return EeDot3(a->x, a->y, a->z, a->x, a->y, a->z);
}

static __inline__ int Count(const LightList *self)
{
    return self->count;
}

static __inline__ LightInRange *At(int i)
{
    return &D_FE_00251748[i].value;
}

static __inline__ int Touches(const Sphere *a, const Sphere *b)
{
    AVec3 delta;
    float reach;

    reach = a->radius;
    Subtract(&delta, a, b);
    reach += b->radius;
    return LengthSquared(&delta) < reach * reach ? 1 : 0;
}

static __inline__ ApeInstance **Place(const InstanceArray *self, int i)
{
    return &self->items[i];
}

static __inline__ ApeInstance *Next(const InstanceArray *self, int *left)
{
    if (*left != 0) {
        --*left;
        return *Place(self, *left);
    }
    return 0;
}

static __inline__ void AddLight(LightSet *self, const LightInRange *entry)
{
    int place = self->count;

    self->count = place + 1;
    self->light[place] = entry->light;
}

void FindLocalLights__11ApeInstance(ApeInstance *self)
{
    int left;
    ApeInstance *next;
    ApeInstance *light;
    LightNode *node;
    LightNode *other;
    int i;

    if (!D_FE_0024868C) {
        D_FE_0024868C = 1;
        Printf__6ApeLogPCce(D_FE_00133E28, D_FE_00134D48, 0x149, D_FE_00134E18, D_FE_00134E40);
    }
    self->lights->count = self->lights->fixedCount;
    if (self->lights->count == 4) {
        return;
    }
    if (D_FE_00251730.count == 0) {
        return;
    }
    left = D_FE_00251730.count;
    D_FE_00251808.head = D_FE_00251808.tail = 0;
    D_FE_00251808.count = 0;
    left--;
    next = *Place(&D_FE_00251730, left);
    do {
        light = next;
        next = Next(&D_FE_00251730, &left);
        if ((light->flags & (1UL << 32)) && (self->groups & light->groups) && Touches(&self->sphere, &light->sphere)) {
            AVec3 delta;
            AVec3 copy;
            int count = Count(&D_FE_00251808);
            float distance;

            Subtract(&delta, &self->position, &light->position);
            {
                LightInRange *entry = &D_FE_00251748[count].value;

                entry->light = light;
                distance = LengthSquared(&delta);
                EeVuStore(&copy, EeVuLoad(&delta));
                entry->distance = distance;
            }
            for (node = D_FE_00251808.head; node != 0; node = node->next) {
                if (At(count)->distance < node->value.distance) {
                    break;
                }
            }
            InsertBefore__8ApeLListP12ApeLListNodeT1(&D_FE_00251808, &D_FE_00251748[count], node);
            if (count == 11) {
                next = 0;
            }
        }
    } while (next != 0);
    for (other = D_FE_00251808.head; other != 0 && self->lights->count < 4u; other = other->next) {
        AddLight(self->lights, &other->value);
    }
    for (i = self->lights->count; i < 4; i++) {
        self->lights->light[i] = 0;
    }
}
