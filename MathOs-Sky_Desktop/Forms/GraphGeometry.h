#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

namespace MathOsSky {
namespace GraphGeometry {
struct Point { double x, y; };
struct LabelBox { double x, y, width, height; };
struct Node { Point center; LabelBox label; };
struct Pose { Point position; double angle; };

// Same fixed-order ellipse as the approved SVG. Labels occupy outer lanes.
inline std::vector<Node> layout(int count, double width, double height) {
    const double pi = 3.14159265358979323846;
    const double cx = width / 2, cy = height / 2;
    const double rx = std::max(25.0, cx - 130), ry = std::max(25.0, cy - 58);
    std::vector<Node> nodes;
    for (int i = 0; i < count; ++i) {
        const double angle = -pi / 2 + i * 2 * pi / count;
        Point p{cx + rx * std::cos(angle), cy + ry * std::sin(angle)};
        LabelBox box;
        if (p.x > cx + 20) {
            box = {p.x + 25, p.y - 17, width - p.x - 29, 34};
        } else if (p.x < cx - 20) {
            box = {4, p.y - 17, p.x - 29, 34};
        } else {
            box = {cx - 85, p.y < cy ? p.y - 55 : p.y + 24, 170, 32};
        }
        nodes.push_back({p, box});
    }
    return nodes;
}
inline Pose pose(Point a, Point b, double progress) {
    const double t = std::max(0.0, std::min(1.0, progress));
    return {{a.x + (b.x-a.x)*t, a.y + (b.y-a.y)*t},
            std::atan2(b.y-a.y, b.x-a.x)*180.0/3.14159265358979323846};
}
inline double distanceToSegment(Point p, Point a, Point b) {
    const double dx = b.x-a.x, dy = b.y-a.y, length = dx*dx+dy*dy;
    const double t = length == 0 ? 0 : std::max(0.0, std::min(1.0,
        ((p.x-a.x)*dx+(p.y-a.y)*dy)/length));
    return std::hypot(p.x-a.x-t*dx, p.y-a.y-t*dy);
}
}
}
