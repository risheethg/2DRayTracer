#include "pch.h"

#include "Ray.h"

Ray::Ray() {

}

Ray::~Ray() {

}

point2 Ray::Cast(const Boundary& boundary) const {
	double den = (boundary.a.x - boundary.b.x) * (orig.y - (orig.y + dir.y)) - (boundary.a.y - boundary.b.y) + (orig.x - (orig.x + dir.x));
	
	if (den == 0) {
		return point2(-1.0, -1.0); //placeholder
	}

	double t = ((boundary.a.x - orig.x) * (orig.y - (orig.y + dir.y)) - (boundary.a.y - orig.y) * (orig.x - (orig.x + dir.x))) / den;
	double u = -((boundary.a.x - boundary.b.x) * (orig.y - (orig.y + dir.y)) - (boundary.a.y - boundary.b.y) * (orig.x - (orig.x + dir.x))) / den;
	
	if (t > 0 && t < 1 && u > 0) {
		// Do reflection
		point2 p = { orig.x + u * dir.x, orig.y + u * dir.y };
		
	}
	else {
		return point2(-1.0, -1.0); //placeholder
	}
}