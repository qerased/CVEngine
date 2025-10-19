#ifndef RAIL_PATH_H
#define RAIL_PATH_H
#include <vector>

#include "vec3.h"

namespace eng::scene
{

struct waypoint
{
    core::math::vec3 pos;
    float yaw{0.f};
    float pitch{0.f};
    float speed{1.f};
    float hold_time{1.f};
};

struct rail_path
{
    void add (const waypoint & wp) { waypoints_.push_back (wp); }
    bool empty () const { return waypoints_.empty (); }
    int count () const { return static_cast<int> (waypoints_.size ()); }
    const waypoint & operator [] (int index) const { return waypoints_[index]; }

    core::math::vec3 interpolate_pos (float t, int i0, int i1)
    {
        return waypoints_[i0].pos * (1.f - t) + waypoints_[i1].pos * t;
    }

private:
    std::vector<waypoint> waypoints_;
};

}

#endif // RAIL_PATH_H