#pragma once

#include <vector>
#include <memory>

#include "hittable.h"

class HittableList : public Hittable
{
    public:
        std::vector<std::shared_ptr<Hittable>> objects;

        HittableList() {};
        HittableList(std::shared_ptr<Hittable> object) {add(object);}

        void clear() {objects.clear();}

        void add(std::shared_ptr<Hittable> object) {objects.push_back(object);};

        bool hit(const Ray& ray, double t_min, double t_max, HitRecord& hit_record) const override;
};