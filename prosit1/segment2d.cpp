#include <iostream>
#include <cmath>
using namespace std;


class Vector2 {
private:
    float x, y;

public:
    Vector2(float x = 0, float y = 0) {
        this->x = x;
        this->y = y;
    }

    float getX() const { return x; }
    float getY() const { return y; }

    float norm() const {
        return sqrt(x * x + y * y);
    }

    float dot(const Vector2& v) const {
        return x * v.x + y * v.y;
    }

    Vector2 dotScalar(float u) const {
        return Vector2(u * x, u * y);
    }

    float cross(const Vector2& v) const {
        return x * v.y - y * v.x;
    }

    Vector2 negate() const {
        return Vector2(-x, -y);
    }

    void print() const {
        cout << "{" << x << ", " << y << "}" << endl;
    }
};



class Point2 {
private:
    float x, y;

public:
    Point2(float x = 0, float y = 0) {
        this->x = x;
        this->y = y;
    }

    float getX() const { return x; }
    float getY() const { return y; }

    void setX(float x) { this->x = x; }
    void setY(float y) { this->y = y; }

    void print() const {
        cout << "{" << x << ", " << y << "}" << endl;
    }

    Vector2 sub(const Point2& p) const {
        return Vector2(x - p.x, y - p.y);
    }

    Point2 add(const Vector2& v) const {
        return Point2(x + v.getX(), y + v.getY());
    }
};



enum IntersectionStatus {
    POINT,
    NON_INTERSECTING,
    COLINEAR_INTERSECTING,
    COLINEAR_NON_INTERSECTING,
    PARALLEL_NON_INTERSECTING
};



class Segment2 {
private:
    Point2 origin;
    Vector2 direction;

public:
    Segment2(Point2 origin, Vector2 direction)
        : origin(origin), direction(direction) {}

    Point2 getOrigin() const {
        return origin;
    }

    Vector2 getDirection() const {
        return direction;
    }

    float length() const {
        return direction.norm();
    }

    IntersectionStatus intersect(
        const Segment2& s,
        Point2& p
    ) const {

        Point2 oa = origin;
        Point2 ob = s.origin;

        Vector2 da = direction;
        Vector2 db = s.direction;

        Vector2 dc = ob.sub(oa);

        float det = da.cross(db);

        if (det != 0.0f) {

            float u = dc.cross(db) / det;
            float v = dc.cross(da) / det;

            if (u >= 0.0f && u <= 1.0f &&
                v >= 0.0f && v <= 1.0f) {

                Vector2 tmp = da.dotScalar(u);
                p = oa.add(tmp);

                return POINT;
            }

            return NON_INTERSECTING;
        }

        float st = dc.cross(da);

        if (det == 0.0f && st == 0.0f) {

            float pj = da.dot(da);

            if (pj == 0.0f) {
                return COLINEAR_NON_INTERSECTING;
            }

            float d1 = dc.dot(da) / pj;
            float d2 = d1 + db.dot(da) / pj;

            if (d1 >= 0.0f && d1 <= 1.0f) {

                p = ob;

                return COLINEAR_INTERSECTING;
            }

            else if (d2 >= 0.0f && d2 <= 1.0f) {

                p = ob.add(db);

                return COLINEAR_INTERSECTING;
            }

            return COLINEAR_NON_INTERSECTING;
        }

        return PARALLEL_NON_INTERSECTING;
    }
};



int main() {

    Point2 p1(0, 0);
    Point2 p2(2, 2);

    Vector2 v1(2, 2);
    Vector2 v2(2, -2);

    Segment2 s1(p1, v1);
    Segment2 s2(p2, v2);

    Point2 intersection;

    IntersectionStatus status = s1.intersect(s2, intersection);

    if (status == POINT) {
        cout << "Intersection : ";
        intersection.print();
    }
    else {
        cout << "Pas d'intersection en un point." << endl;
    }

    return 0;
}