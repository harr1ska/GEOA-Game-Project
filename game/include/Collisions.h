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

    const float signedDistance = (wall ^ sphere.centre).e0123();

    if (signedDistance >= sphere.radius)
        return std::nullopt;

    Collision collision{};

    collision.penetration = sphere.radius - signedDistance;

    collision.normal = TriVector(wall.e1(), wall.e2(), wall.e3(), 0.f);

    return collision;

}
