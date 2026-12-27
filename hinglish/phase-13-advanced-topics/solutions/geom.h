/* geom.h - integer geometry helpers (long long, exact - koi floating point nahi).
 *   cross(o, a, b) > 0 : o -> a -> b LEFT mudta hai (counter-clockwise)
 */
#ifndef GEOM_H
#define GEOM_H
typedef struct { long long x, y; } P;
static inline long long cross(P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
static inline long long dot(P o, P a, P b) { return (a.x - o.x) * (b.x - o.x) + (a.y - o.y) * (b.y - o.y); }
static inline int sgn(long long v) { return (v > 0) - (v < 0); }
static inline long long dist2(P a, P b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); }
static inline long long gcdll(long long a, long long b) { if (a < 0) a = -a; if (b < 0) b = -b; while (b) { long long t = a % b; a = b; b = t; } return a; }
#endif
