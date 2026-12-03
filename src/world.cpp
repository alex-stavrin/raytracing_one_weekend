#include "world.h"

void World::init()
{
    instance.reset(new World());
}

void World::add_hittable(std::shared_ptr<Hittable> hittable)
{
    if(!instance) return;
    instance->hittable_list.add(hittable);
}