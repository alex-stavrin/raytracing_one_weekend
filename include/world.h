#pragma once

#include <memory>
#include "hittable.h"
#include "hittable_list.h"

class World
{
    public:
        World(const World&) = delete;
        World& operator=(const World&) = delete;
        virtual ~World() = default;

        static void init();
        static void add_hittable(std::shared_ptr<Hittable> hittable);
        static HittableList& get_hittable_list() {return instance->hittable_list;};

    private:

        World() = default;

        static inline std::unique_ptr<World> instance = nullptr;
        HittableList hittable_list;
};