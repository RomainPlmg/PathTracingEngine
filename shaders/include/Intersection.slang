import Types;
import Constants;

HitInfo HitSphere(Ray ray, Sphere sphere) {
    /**************************************/
    /* Check intersection with the sphere */
    /**************************************/
    /*
       Ray equation -> P(t) = O + tD (O - origin, D - direction, t - distance from the ray origin to the sphere)
       Sphere equation -> All points P at the exact same distance R from the center C
       So ||P-C|| = R (Vector norm)

       We want to find t:
       ||P-C|| = R
       <=> (P-C).(P-C) = R²
       <=> R² = P.P - 2P.C + C.C
       <=> R² = (O + tD).(O + tD) - 2(O + tD).C + C.C
       <=> R² = O.O + 2t(O.D) + t²(D.D) - 2(O.C) - 2t(D.C) + C.C
       <=> R² = t²(D.D) + 2t(O.D - D.C) + O.O + C.C - 2(O.C)
       <=> R² = t²(D.D) + 2t(O.D - D.C) + O.O + C.C - 2(O.C)
       <=> t²(D.D) + 2t(D.(O-C)) + ((O-C).(O-C) - R²) = 0

       Let L = O-C -> Vector from the ray origin to the sphere center
       t²(D.D) + 2t(D.L) + (L.L - R²) = 0

       Final equation is at² + tb + c, with:
       a = D.D
       b = 2(D.L)
       c = L.L - R²

       We calculate discriminant to find t
       del = b² - 4ac
       del < 0 -> No solution, the ray is not intersecting the sphere
       del = 0 -> One solution, single intersection point (the ray grazes the sphere)
       del > 0 -> Two solutions, the ray passes through the sphere
    */

    HitInfo info;

    float3 oc = ray.origin - sphere.center;
    float a = dot(ray.direction, ray.direction);
    float b = 2 * dot(ray.direction, oc);
    float c = dot(oc, oc) - sphere.radius * sphere.radius;

    float delta = b * b - 4 * a * c;
    if (delta < 0) {  // No solution
        info.hit = false;
        info.dist = -1.0;
        return info;
    }

    var x1 = (-b - sqrt(delta)) / (2 * a);
    var x2 = (-b + sqrt(delta)) / (2 * a);

    info.dist = x1 >= EPSILON ? x1 : x2;
    info.hit = info.dist >= EPSILON ? true : false;
    info.point = ray.origin + ray.direction * info.dist;

    float3 normal = normalize(info.point - sphere.center);
    info.frontFace = dot(ray.direction, normal) < 0;
    info.normal = info.frontFace ? normal : -normal;

    info.materialID = sphere.materialID;

    return info;
}

// Moller-Trumbore intersection, see https://en.wikipedia.org/wiki/M%C3%B6ller%E2%80%93Trumbore_intersection_algorithm
HitInfo HitTriangle(Ray ray, Triangle triangle) {
    HitInfo info;

    float3 edge1 = triangle.V1.position - triangle.V0.position;
    float3 edge2 = triangle.V2.position - triangle.V0.position;

    float3 rayCrossE2 = cross(ray.direction, edge2);
    float det = dot(edge1, rayCrossE2);

    if (abs(det) < EPSILON) {
        info.hit = false;
        return info;
    }

    float invDet = 1.0 / det;
    float3 s = ray.origin - triangle.V0.position;
    float u = invDet * dot(s, rayCrossE2);

    if (u < -EPSILON || u - 1 > EPSILON) {  // Ray passes outside edge2's bounds
        info.hit = false;
        return info;
    }

    float3 sCrossE1 = cross(s, edge1);
    float v = invDet * dot(ray.direction, sCrossE1);

    if (v < -EPSILON || u + v - 1 > EPSILON) {  // Ray passes outside edge1's bounds
        info.hit = false;
        return info;
    }

    // The ray line intersects with the triangle.
    // We compute t to find where on the ray the intersection is.
    float t = invDet * dot(edge2, sCrossE1);

    if (t > EPSILON)  // Ray intersection
    {
        info.hit = true;
        info.dist = t;
        info.point = ray.origin + ray.direction * info.dist;
        info.frontFace = dot(ray.direction, triangle.V0.normal) < 0;
        info.normal = info.frontFace ? triangle.V0.normal : -triangle.V0.normal;
        info.materialID = triangle.V0.materialID;
    } else {  // This means that there is a line intersection but not a ray intersection.
        info.hit = false;
    }

    return info;
}
