/* Finish loading the world associated with this instance. */

struct ApeWorld;

struct ApeLevelInst {
    struct ApeWorld *world;
};

extern void EndLoad__8ApeWorld(struct ApeWorld *world);

void EndLoad__12ApeLevelInst(struct ApeLevelInst *instance)
{
    EndLoad__8ApeWorld(instance->world);
}
