/* Balcony_Update__FP4Mobyf -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the balcony: brings queued enemies back one at a time, and makes it fall once its
 * tether is gone.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float right_w;                  /* 0x0C */
    VEC3 up;                        /* 0x10 */
    float up_w;                     /* 0x1C */
    VEC3 forward;                   /* 0x20 */
    float forward_w;                /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float pos_w;                    /* 0x3C */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MobyPtrCircularArray3 {
    struct Moby *slots[3];          /* 0x00 */
    int head;                       /* 0x0C */
    int tail;                       /* 0x10 */
} MobyPtrCircularArray3;

typedef struct BalconyParams {
    Moby *tether;                   /* 0x00 */
} BalconyParams;

typedef struct AudioEventConfig {
    float field_00;                 /* 0x00 */
    float field_04;                 /* 0x04 */
    float field_08;                 /* 0x08 */
    float field_0C;                 /* 0x0C */
    unsigned int field_10;          /* 0x10 */
    unsigned char field_14;         /* 0x14 */
} AudioEventConfig;

extern SOUND_ASSET_HANDLE D_L29_003BF080;
extern SOUND_ASSET_HANDLE D_L29_003BF088;
extern AudioEventConfig D_L29_002BEB88;
extern void decrementTimers__21MobyPtrCircularArray3f(MobyPtrCircularArray3 *self, float dt);
extern Moby *front__21MobyPtrCircularArray3(MobyPtrCircularArray3 *self);
extern void pop_front__21MobyPtrCircularArray3(MobyPtrCircularArray3 *self);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *self,
                                                                 const SOUND_ASSET_HANDLE *sound,
                                                                 float volume, float pitch, int a,
                                                                 float distance, unsigned char b,
                                                                 int c);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d,
                                              const VEC3 *pos, unsigned int e, int f);
extern void Balcony_ClearQueue__FP4Moby(Moby *self);
extern void Balcony_HelpCheck__FP4Moby(Moby *self);
extern int Balcony_Fall__FP4Moby(Moby *self);

static __inline__ int IsEmpty(const MobyPtrCircularArray3 *queue)
{
    return queue->slots[queue->head] == 0;
}

void Balcony_Update__FP4Mobyf(Moby *self, float dt)
{
    MobyPtrCircularArray3 *queue = self->state;
    BalconyParams *params = self->params;

    decrementTimers__21MobyPtrCircularArray3f(queue, dt);
    self->timer -= dt;
    if (params->tether != 0 && !(params->tether->flags & 1))
        params->tether = 0;
    if (params->tether == 0 && self->mode != 2) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003BF080, 1.0f, 1.0f,
                                                              1, 1.0f, 0, 0);
        self->mode = 2;
        Balcony_ClearQueue__FP4Moby(self);
    }
    if (self->mode != 2)
        Balcony_HelpCheck__FP4Moby(self);
    if (self->mode == 0) {
        if (self->timer <= 0.0f && !IsEmpty(queue)
            && front__21MobyPtrCircularArray3(queue)->timer <= 0.0f) {
            self->mode = 1;
            self->timer = 0.5f;
        }
    } else if (self->mode == 1) {
        if (self->timer <= 0.0f) {
            Moby *enemy = front__21MobyPtrCircularArray3(queue);

            pop_front__21MobyPtrCircularArray3(queue);
            self->flags &= ~0x10;
            enemy->flags &= ~8;
            self->timer = 3.0f;
            self->mode = 0;
        }
    } else if (self->mode == 2) {
        if (Balcony_Fall__FP4Moby(self)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003BF088, 1.0f,
                                                                  1.0f, 1, 1.0f, 0, 0);
            AudioEvent_Create__FffffPC4VEC3Uib(D_L29_002BEB88.field_00, D_L29_002BEB88.field_04,
                                               D_L29_002BEB88.field_08, D_L29_002BEB88.field_0C,
                                               &self->pos, D_L29_002BEB88.field_10,
                                               D_L29_002BEB88.field_14);
            self->flags |= 0x10;
            self->mode = 3;
        }
    }
}
