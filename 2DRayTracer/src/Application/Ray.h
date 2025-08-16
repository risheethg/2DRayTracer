#pragma once
#include "Boundary.h"

class Ray
{
public:
	Ray();
	Ray(const point2& origin, const vec2& direction) : orig(origin), dir(direction) {};
	
	~Ray();

	const point2& Origin() const { return orig; }
	const vec2& Direction() const { return dir; }
	
	//point2 At(double t) {
	//	return orig + t * dir;
	//}

	point2 Cast(const Boundary& boundary) const;

private:
	point2 orig;
	vec2 dir;
};

