# ifndef VECTOR2D_HPP
# define VECTOR2D_HPP
# include <cmath>

class Vector2D {
    public:
    double x, y;
    static const Vector2D ZERO;

    Vector2D() : x(0.0), y(0.0) {}
    Vector2D(double initX, double initY) : x(initX), y(initY) {}

    Vector2D plus(Vector2D other) const {
        return Vector2D(x + other.x, y + other.y);
    }
    
    Vector2D minus(Vector2D other) const {
        return Vector2D(x - other.x, y - other.y);
    }
    
    Vector2D times(Vector2D other) const {
        return Vector2D(x * other.x, y * other.y);
    }
    
    Vector2D dividedBy(Vector2D other) const {
        return Vector2D(x / other.x, y / other.y);
    }

    Vector2D normalize() const {
        double m = std::sqrt(x*x + y*y);
        if (m == 0) {
            return Vector2D(0, 0);
        }
        return Vector2D(x / m, y / m);
    }
};

# endif