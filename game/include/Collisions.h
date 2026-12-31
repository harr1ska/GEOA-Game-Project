#pragma once
#include <optional>
#include "PGA.h"


struct SphereCollider {

	TriVector centre = {};
	float radius = 0.f;

};

struct Collision {

	float penetration = 0.f;
	TriVector normal = {};

};


static std::optional<Collision> DetectCollision(const SphereCollider& sphere, const Vector& wall) {

    const float distance = (wall ^ sphere.centre).e0123();

    if (distance >= sphere.radius)
        return std::nullopt;

    Collision collision = {};

    collision.penetration = sphere.radius - distance;

    collision.normal = TriVector(wall.e1(), wall.e2(), wall.e3(), 0.f);

    return collision;

}


static std::optional<Collision> DetectCollision(const SphereCollider& a, const SphereCollider& b) {

    const float distance = (a.centre & b.centre).Norm();

    if (distance >= a.radius + b.radius)
        return std::nullopt;

    Collision collision = {};

    collision.penetration = (a.radius + b.radius) - distance;
    collision.normal = a.centre - b.centre / distance;              // Edge case: if the distance between the spheres is zero, there will be a divide-by-zero error

    return collision;

}
