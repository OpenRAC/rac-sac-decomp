/* Update__15AglMaterialAnim -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the three channels of a material animation, at most once per frame.
 */

typedef struct AglMaterialAnimChannel {
    char pad_00[0x30];
} AglMaterialAnimChannel;

typedef struct AglMaterialAnim {
    int frame;                      /* 0x00 */
    char pad_04[4];
    AglMaterialAnimChannel channels[3];     /* 0x08 */
} AglMaterialAnim;

typedef struct Ape {
    int frame;                      /* 0x00 */
} Ape;

typedef struct AnimTime {
    float delta;                    /* 0x00 */
} AnimTime;

extern AnimTime _18AglMaterialAnimMgr$s_timeDelta;
extern Ape *Inst__3Ape(void);
extern void Update__22AglMaterialAnimChannelf(AglMaterialAnimChannel *self, float dt);

void Update__15AglMaterialAnim(AglMaterialAnim *self)
{
    float dt;

    if (self->frame == Inst__3Ape()->frame)
        return;
    self->frame = Inst__3Ape()->frame;
    dt = _18AglMaterialAnimMgr$s_timeDelta.delta;
    Update__22AglMaterialAnimChannelf(&self->channels[0], dt);
    Update__22AglMaterialAnimChannelf(&self->channels[1], dt);
    Update__22AglMaterialAnimChannelf(&self->channels[2], dt);
}
