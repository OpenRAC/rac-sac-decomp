/* Electric_Update__FP13Electric_Data -- 1336 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances an electric effect: emits its segments in the order the config
 * asks for, waits for the configured delay and then sets up the fade out.
 */

typedef struct Electric_Config {
    unsigned int segmentCount; /* 0x00 */
    char pad_04[0x10];
    float delay;               /* 0x14 */
    char pad_18[0x8];
    int startMode;             /* 0x20 */
    int endMode;               /* 0x24 */
} Electric_Config;

typedef struct Electric_Data {
    char pad_00[0x20];
    Electric_Config *config;   /* 0x20 */
    float timer;               /* 0x24 */
    float offsetX;             /* 0x28 */
    float offsetY;             /* 0x2C */
    signed char state;         /* 0x30 */
    unsigned char toEmit;      /* 0x31 */
    unsigned char emitted;     /* 0x32 */
    unsigned char unk_33;
    unsigned char unk_34;
    unsigned char unk_35;
    unsigned char unk_36;
    unsigned char unk_37;
    unsigned char unk_38;
} Electric_Data;

typedef struct Electric_Segment {
    char pad_00[0xC];
    float offsetX;             /* 0x0C */
    float offsetY;             /* 0x10 */
} Electric_Segment;

/* Emits one segment; returns 0 when no particle is available. */
extern Electric_Segment *func_L03_1460A8(Electric_Data *self, int index, int mode);

void Electric_Update__FP13Electric_Data(Electric_Data *self)
{
    Electric_Config *config = self->config;

    if (self->state == 0) {
        if (config->startMode == 4) {
            int i;

            for (i = config->segmentCount - 1; i >= 0; i--) {
                if (func_L03_1460A8(self, i, 2) == 0)
                    return;
            }
            self->timer = 0.0f;
            self->state = 1;
            self->emitted = config->segmentCount;
        } else if (config->startMode == 1) {
            while (self->toEmit != 0) {
                if (self->emitted == config->segmentCount) {
                    self->timer = 0.0f;
                    self->state = 1;
                    return;
                }
                if (func_L03_1460A8(self, self->emitted, self->toEmit == 1 ? 0 : 2) == 0)
                    return;
                self->toEmit--;
                self->emitted++;
            }
        } else if (config->startMode == 2) {
            if (self->toEmit != 0) {
                unsigned int index;
                Electric_Segment *first;
                Electric_Segment *second;
                float old;

                if (self->emitted == config->segmentCount) {
                    self->timer = 0.0f;
                    self->unk_34 = 1;
                    self->state = 1;
                    return;
                }
                self->unk_34 = 2;
                index = (unsigned int)(self->emitted * 0.5f);
                self->unk_37 = index;
                first = func_L03_1460A8(self, index, 0);
                if (first == 0)
                    return;
                index = config->segmentCount - index - 1;
                self->unk_36 = index;
                second = func_L03_1460A8(self, index, 1);
                if (second == 0)
                    return;
                if (index == config->segmentCount * 0.5f) {
                    second->offsetX = 0.0f;
                    second->offsetY = 0.0f;
                }
                old = second->offsetX;
                second->offsetX = self->offsetX;
                self->offsetX = old;
                old = second->offsetY;
                second->offsetY = self->offsetY;
                self->offsetY = old;
                self->toEmit = 0;
                self->emitted += 2;
                if (self->emitted == config->segmentCount) {
                    first->offsetX = first->offsetY = 0.0f;
                }
            }
        } else if (config->startMode == 3) {
            unsigned int middle = (unsigned int)(config->segmentCount * 0.5f);
            unsigned int step = (unsigned int)(self->emitted * 0.5f);

            if (self->toEmit != 0) {
                Electric_Segment *segment;
                float old;

                if (self->emitted == config->segmentCount) {
                    self->timer = 0.0f;
                    self->state = 1;
                    return;
                }
                if (func_L03_1460A8(self, middle + step, 0) == 0)
                    return;
                segment = func_L03_1460A8(self, middle - step - 1, 1);
                if (segment == 0)
                    return;
                old = segment->offsetX;
                segment->offsetX = self->offsetX;
                self->offsetX = old;
                old = segment->offsetY;
                segment->offsetY = self->offsetY;
                self->offsetY = old;
                self->toEmit = 0;
                self->emitted += 2;
            }
        }
        if (config->startMode == 0) {
            if (self->toEmit == 1) {
                unsigned int i;

                for (i = 0; i < config->segmentCount; i++) {
                    if (func_L03_1460A8(self, i, 5) == 0)
                        return;
                }
                self->toEmit = 0;
                self->emitted = config->segmentCount;
            } else {
                self->state = 1;
                self->timer = 0.0f;
            }
        }
    } else if (self->state == 1) {
        if (config->delay < 0.0f && self->timer == 0.0f)
            return;
        self->timer += 1.0f / 25.0f;
        if (!(self->timer >= config->delay))
            return;
        self->timer = 0.0f;
        self->state = 2;
        self->toEmit = 1;
        self->unk_33 = 0;
    }

    if (self->state == 2) {
        if (self->emitted == 0)
            self->state = 3;
        if (config->endMode == 4 || config->endMode == 0) {
            self->unk_33 = config->segmentCount;
        } else if (config->endMode == 3) {
            unsigned int middle = (unsigned int)(config->segmentCount * 0.5f);

            self->unk_34 = 2;
            self->unk_35 = 0;
            self->unk_36 = self->unk_33 + middle;
            self->unk_37 = middle - self->unk_33 - 1;
            self->unk_38 = config->segmentCount - 1;
        }
    }
}
