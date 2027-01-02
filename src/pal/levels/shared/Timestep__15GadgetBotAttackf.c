struct TimedObject {
    unsigned char reserved[0xC];
    float timer;
};

void Timestep__15GadgetBotAttackf(struct TimedObject *object, float elapsed)
{
    object->timer = object->timer - 1.0f / 25.0f;
}
