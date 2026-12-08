#include "hittable_list.h"

bool HittableList::hit(const Ray& ray, const Interval& interval, HitRecord& hit_record) const
{
    HitRecord temp_record;
    bool did_hit_anything = false;
    double closest_so_far = interval.max;

    for(const auto& object : objects)
    {
        if(object->hit(ray, Interval(interval.min, closest_so_far), temp_record))
        {
            did_hit_anything = true;
            closest_so_far = temp_record.t;
            hit_record = temp_record;
        }
    }

    return did_hit_anything;
}