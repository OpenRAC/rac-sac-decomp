struct TimedObject {
    unsigned char reserved[0xC];
    float timer;
};

void Timestep__13CPShootTargetf(struct TimedObject *object, float elapsed)
{
    object->timer = object->timer + 0.033333335f;
}
