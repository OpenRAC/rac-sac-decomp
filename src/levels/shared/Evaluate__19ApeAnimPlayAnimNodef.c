/* Evaluate__19ApeAnimPlayAnimNodef -- 1028 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the playback time of the node's animation according to its play
 * mode, then evaluates every child node at the resulting time.
 * When time runs backwards, the two play-once modes have the same body in two
 * separate branches, as in the retail code.
 */

typedef struct ApeAnim {
    char pad_00[0x8];
    float duration;             /* 0x08 */
} ApeAnim;

typedef struct ApeAnimNode ApeAnimNode;

typedef struct ApeAnimNodeVtbl {
    char pad_00[0x10];
    short evaluate_delta;       /* 0x10 */
    short evaluate_index;       /* 0x12 */
    void (*evaluate)(void *self, float time); /* 0x14 */
} ApeAnimNodeVtbl;

struct ApeAnimNode {
    char pad_00[0xC];
    ApeAnimNodeVtbl *vtbl;      /* 0x0C */
};

typedef struct ApeAnimNodeList {
    ApeAnimNode **items;        /* 0x00 */
    unsigned short count;       /* 0x04 */
} ApeAnimNodeList;

typedef struct ApeAnimPlayAnimNode {
    char pad_00[0x2C];
    int loop_count;             /* 0x2C */
    float total_time;           /* 0x30 */
    float speed;                /* 0x34 */
    float time;                 /* 0x38 */
    int mode;                   /* 0x3C */
    ApeAnim *anim;              /* 0x40 */
    ApeAnimNodeList children;   /* 0x44 */
    char pad_4C[0xC];
    unsigned char reversed;     /* 0x58 */
    unsigned char finished;     /* 0x59 */
} ApeAnimPlayAnimNode;

enum { PLAY_ONCE = 0, PLAY_LOOP = 1, PLAY_PING_PONG = 2, PLAY_ONCE_BACKWARDS = 3 };

static __inline__ void AdvanceOnce(ApeAnimPlayAnimNode *self, ApeAnim *anim, float dt)
{
    self->time += dt;
    if (self->time > anim->duration) {
        self->time = anim->duration;
        self->finished = 1;
    }
}

static __inline__ unsigned int Count(ApeAnimNodeList *list)
{
    return list->count;
}

static __inline__ ApeAnimNode **At(ApeAnimNodeList *list, unsigned int i)
{
    return &list->items[i];
}

void Evaluate__19ApeAnimPlayAnimNodef(ApeAnimPlayAnimNode *self, float dt)
{
    unsigned int i;
    ApeAnim *anim = self->anim;

    if (anim == 0 || anim->duration == 0.0f) {
        return;
    }
    dt *= self->speed;
    if (dt > 0.0f) {
        self->total_time += dt;
        if (self->mode == PLAY_ONCE || self->mode == PLAY_ONCE_BACKWARDS) {
            AdvanceOnce(self, anim, dt);
        } else if (self->mode == PLAY_LOOP) {
            float duration;

            self->time += dt;
            duration = anim->duration;
            if (self->time > duration) {
                self->loop_count++;
                while (self->time > duration) {
                    self->time -= duration;
                }
            }
        } else if (self->mode == PLAY_PING_PONG) {
            float duration = anim->duration;

            if (self->reversed) {
                self->time -= dt;
                if (self->time < 0.0f) {
                    self->loop_count++;
                    self->time = -self->time;
                    self->reversed = 0;
                }
            } else {
                self->time += dt;
                if (self->time > duration) {
                    self->loop_count++;
                    while (self->time > duration) {
                        self->time -= duration;
                    }
                    self->reversed = 1;
                    self->time = duration - self->time;
                }
            }
        }
    } else {
        self->total_time -= dt;
        if (self->mode == PLAY_ONCE) {
            AdvanceOnce(self, anim, dt);
            if (self->time < 0.0f) {
                self->time = 0.0f;
            }
        } else if (self->mode == PLAY_LOOP) {
            float duration;

            self->time += dt;
            duration = anim->duration;
            if (self->time > duration) {
                self->loop_count++;
                while (self->time > duration) {
                    self->time -= duration;
                }
            } else if (self->time < 0.0f) {
                self->loop_count++;
                while (self->time < 0.0f) {
                    self->time += duration;
                }
            }
        } else if (self->mode == PLAY_ONCE_BACKWARDS) {
            AdvanceOnce(self, anim, dt);
            if (self->time < 0.0f) {
                self->time = 0.0f;
            }
        } else if (self->mode == PLAY_PING_PONG) {
            float duration = anim->duration;

            if (self->reversed) {
                self->time -= dt;
                if (self->time < 0.0f) {
                    self->loop_count++;
                    self->time = -self->time;
                    self->reversed = 0;
                }
            } else {
                self->time += dt;
                if (self->time > duration) {
                    self->loop_count++;
                    while (self->time > duration) {
                        self->time -= duration;
                    }
                    self->reversed = 1;
                    self->time = duration - self->time;
                }
            }
        }
    }

    for (i = 0; i < Count(&self->children); i++) {
        ApeAnimNode *child;

        if (self->mode == PLAY_ONCE_BACKWARDS) {
            child = *At(&self->children, i);
            child->vtbl->evaluate((char *)child + child->vtbl->evaluate_delta,
                                  self->anim->duration - self->time);
        } else {
            child = *At(&self->children, i);
            child->vtbl->evaluate((char *)child + child->vtbl->evaluate_delta, self->time);
        }
    }
}
