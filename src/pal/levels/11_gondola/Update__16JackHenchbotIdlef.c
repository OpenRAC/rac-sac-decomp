/* Update__16JackHenchbotIdlef -- 112 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the reposition update and adds a twenty-fifth to the idle time on each call. While
 * the time is below six, the content is switched off if there are active henchbots.
 */

typedef struct IdleContent {
    char pad_00[0x0C];
    unsigned char enabled;      /* 0x0C */
} IdleContent;

typedef struct StateOwner {
    char pad_00[0x0C];
    IdleContent *content;       /* 0x0C */
} StateOwner;

typedef struct JackHenchbotIdle {
    int field_00;
    StateOwner *owner;          /* 0x04 */
    const void *vtable;         /* 0x08 */
    int field_0C;
    float time;                 /* 0x10 */
} JackHenchbotIdle;

extern void Update__15JOAT_Repositionf(JackHenchbotIdle *self, float dt);
extern int HenchbotJack_GetActiveMobyCount__Fv(void);

void Update__16JackHenchbotIdlef(JackHenchbotIdle *self, float dt)
{
    IdleContent *content = self->owner->content;

    Update__15JOAT_Repositionf(self, dt);
    self->time += 1.0f / 25.0f;
    if (self->time < 6.0f && HenchbotJack_GetActiveMobyCount__Fv() != 0)
        content->enabled = 0;
}
