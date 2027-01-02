/* Begin__25ArenaAmoeboidSmall_Spewed -- 84 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the looping spewed animation and gives the blob its first upward speed.
 */

typedef struct AnimData AnimData;

typedef struct SpewedData {
    void *parent;                   /* 0x00 */
    float riseSpeed;                /* 0x04 */
} SpewedData;

typedef struct StateMachine {
    char pad_00[0xC];
    SpewedData *data;               /* 0x0C */
} StateMachine;

typedef struct ArenaAmoeboidSmall_Spewed {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    unsigned char field_0C;         /* 0x0C */
} ArenaAmoeboidSmall_Spewed;

extern const AnimData D_L03_002D4598;
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaAmoeboidSmall_Spewed *self, const AnimData *anim,
    int restart, int loop, float time);

void Begin__25ArenaAmoeboidSmall_Spewed(ArenaAmoeboidSmall_Spewed *self)
{
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4598, 0, 1, 0.0f);
    self->field_0C = 0;
    self->machine->data->riseSpeed = 3.0f * (1.0f / 25.0f);
}
