/* BlasterShot_EmitStreaks__FP4MobyP4VEC4 -- 528 bytes. LEVEL3.REL 0x0E2FA8 (5 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0xC; 15 of 132 words differ.
 * Everything after the prologue is the same instruction stream, but the
 * compiled code keeps the supplied position pointer and the burst count in
 * each other's saved registers compared with retail, so the save order in
 * the prologue and every later use of those two registers differ. Mismatch
 * class: register allocation of two long-lived locals.
 *
 * Emits three streak particle bursts for a blaster shot: one at the shot's
 * own position and two at points interpolated between the shot and a
 * supplied position, with the burst count reduced for higher-tier shots.
 *
 * Reopen by changing the order in which the burst count and the position
 * pointer first appear in the source, for example computing the count from
 * a conditional expression instead of an if chain.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    unsigned int idx; /* 0x20 */
    char pad_24[4];
    unsigned char flag; /* 0x28 */
} BlasterInfo;

typedef struct {
    char pad_00[0x20];
    Vec3 n; /* 0x20 */
    char pad_2C[4];
    Vec3 pos; /* 0x30 */
    char pad_3C[0x1C];
    BlasterInfo *info; /* 0x58 */
} Moby;

typedef struct {
    float p[3];
    float a;
    float b;
    float n[3];
    float c;
    void *tab;
} STREAK_ConeEmitter;

typedef struct {
    char pad_00[0x24];
    int w24;
    char pad_28[0x20];
} StreakRow;

typedef struct {
    char pad_00[0x28];
    int w28;
} StreakConf;

extern int D_L03_00295268;
extern StreakConf g_blasterShot_streak_conf;
extern const StreakRow D_L03_002D6638[];

static __inline__ void copy3(float *d, Vec3 *s)
{
    d[0] = s->x;
    d[1] = s->y;
    d[2] = s->z;
}

static __inline__ void neg3(float *d, Vec3 *s)
{
    d[0] = -s->x;
    d[1] = -s->y;
    d[2] = -s->z;
}

extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int id, STREAK_ConeEmitter *e, int n, float a, float b);

void BlasterShot_EmitStreaks__FP4MobyP4VEC4(Moby *o, float *p)
{
    STREAK_ConeEmitter l;
    BlasterInfo *info;
    int n;

    if (D_L03_00295268 >= 0) {
        copy3(l.p, &o->pos);
        l.a = 0.5f;
        l.b = 0.55f;
        neg3(l.n, &o->n);
        l.c = 0.98f;
        info = o->info;
        g_blasterShot_streak_conf.w28 = D_L03_002D6638[info->idx].w24;
        l.tab = &g_blasterShot_streak_conf;
        n = 3;
        if (info->flag) {
            if (info->idx >= 3) {
                n = 2;
                if (info->idx >= 2)
                    n = 1;
            }
        }
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_00295268, &l, n, 0.0f, 0.0f);
        l.p[0] = (o->pos.x - p[0]) * 0.3f + p[0];
        l.p[1] = (o->pos.y - p[1]) * 0.3f + p[1];
        l.p[2] = (o->pos.z - p[2]) * 0.3f + p[2];
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_00295268, &l, n, 0.0f, 0.0f);
        l.p[0] = (o->pos.x - p[0]) * 0.6f + p[0];
        l.p[1] = (o->pos.y - p[1]) * 0.6f + p[1];
        l.p[2] = (o->pos.z - p[2]) * 0.6f + p[2];
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_00295268, &l, n, 0.0f, 0.0f);
    }
}
