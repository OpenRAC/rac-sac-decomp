/* QuickEvaluate__19ApeAnimPlayAnimNodef -- 792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the playback time of the node's animation according to its play
 * mode (once, loop, ping-pong, once backwards) without posing the children.
 * Going forwards, the two once modes are separate branches with the same body;
 * the retail code tests them separately and runs one body for both.
 */

typedef struct ApeAnim {
    char pad_00[0x8];
    float duration;             /* 0x08 */
} ApeAnim;

typedef struct ApeAnimPlayAnimNode {
    char pad_00[0x2C];
    int loop_count;             /* 0x2C */
    float total_time;           /* 0x30 */
    float speed;                /* 0x34 */
    float time;                 /* 0x38 */
    int mode;                   /* 0x3C */
    ApeAnim *anim;              /* 0x40 */
    char pad_44[0x14];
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

void QuickEvaluate__19ApeAnimPlayAnimNodef(ApeAnimPlayAnimNode *self, float dt)
{
    ApeAnim *anim = self->anim;

    if (anim == 0 || anim->duration == 0.0f) {
        return;
    }
    dt *= self->speed;
    if (dt > 0.0f) {
        self->total_time += dt;
        if (self->mode == PLAY_ONCE) {
            AdvanceOnce(self, anim, dt);
        } else if (self->mode == PLAY_ONCE_BACKWARDS) {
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
}
