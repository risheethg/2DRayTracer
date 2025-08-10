#pragma once

class Ray
{
public:
	Ray();
	Ray(const point3& origin, const vec3& direction) : orig(origin), dir(direction) {};
	
	~Ray();

	const point3& Origin() const { return orig; }
	const vec3& Direction() const { return dir; }
	
	point3 At(double t) {
		return orig + t * dir;
	}

private:
	point3 orig;
	vec3 dir;
};

