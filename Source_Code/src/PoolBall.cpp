#include "PoolBall.hpp"
#include "Constants.hpp"
#include <cmath>
using namespace sf;

static const float PI_BOLA = 3.14159265f;

static const char* const GLYPH[10] = {
    "111101101101111",
    "010110010010111",
    "111001111100111",
    "111001111001111",
    "101101111001001",
    "111100111001111",
    "111100111101111",
    "111001010010010",
    "111101111101111",
    "111101111001111"
};

struct V3 {
    float x, y, z;
};

static V3 v3(float x, float y, float z) {
    V3 r;
    r.x = x; r.y = y; r.z = z;
    return r;
}

static V3 normalkan(V3 a) {
    float l = std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
    if (l < 0.000001f) return v3(0.0f, 0.0f, 1.0f);
    return v3(a.x / l, a.y / l, a.z / l);
}

static V3 putar(const float* R, V3 p) {
    return v3(R[0] * p.x + R[1] * p.y + R[2] * p.z,
              R[3] * p.x + R[4] * p.y + R[5] * p.z,
              R[6] * p.x + R[7] * p.y + R[8] * p.z);
}

static Vector2f proyeksi(const float* R, V3 p, Vector2f o, float r) {
    V3 w = putar(R, p);
    float x = w.x;
    float y = w.y;
    if (w.z < 0.0f) {
        float l = std::sqrt(x * x + y * y);
        if (l > 0.00001f) { x /= l; y /= l; }
    }
    return Vector2f(o.x + r * x, o.y + r * y);
}

static V3 titikBola(V3 c, V3 e1, V3 e2, float u, float v) {
    return normalkan(v3(c.x + u * e1.x + v * e2.x,
                        c.y + u * e1.y + v * e2.y,
                        c.z + u * e1.z + v * e2.z));
}

static void tambahLingkaran(VertexArray& va, const float* R, Vector2f o, float r,
                            V3 c, V3 e1, V3 e2, float rho, Color warna) {
    if (putar(R, c).z < 0.05f) return;

    const int SEG = 12;
    Vector2f pusat = proyeksi(R, c, o, r);

    for (int i = 0; i < SEG; i++) {
        float a0 = 2.0f * PI_BOLA * i / SEG;
        float a1 = 2.0f * PI_BOLA * (i + 1) / SEG;

        Vector2f p0 = proyeksi(R, titikBola(c, e1, e2, rho * std::cos(a0), rho * std::sin(a0)), o, r);
        Vector2f p1 = proyeksi(R, titikBola(c, e1, e2, rho * std::cos(a1), rho * std::sin(a1)), o, r);

        va.append(Vertex(pusat, warna));
        va.append(Vertex(p0, warna));
        va.append(Vertex(p1, warna));
        va.append(Vertex(p1, warna));
    }
}

static void tambahAngka(VertexArray& va, const float* R, Vector2f o, float r,
                        V3 c, V3 e1, V3 e2, int nomor) {
    if (putar(R, c).z < 0.05f) return;

    char teks[3];
    int  n = 0;
    if (nomor >= 10) teks[n++] = (char)('0' + (nomor / 10) % 10);
    teks[n++] = (char)('0' + nomor % 10);

    float px    = 0.12f;
    float lebar = n * 3 * px + (n - 1) * px;
    float x0    = -lebar / 2.0f;
    float y0    = -5.0f * px / 2.0f;

    for (int k = 0; k < n; k++) {
        const char* g = GLYPH[teks[k] - '0'];
        for (int baris = 0; baris < 5; baris++) {
            for (int kolom = 0; kolom < 3; kolom++) {
                if (g[baris * 3 + kolom] != '1') continue;

                float u = x0 + (k * 4 + kolom) * px;
                float v = y0 + baris * px;

                va.append(Vertex(proyeksi(R, titikBola(c, e1, e2, u, v), o, r), Color::Black));
                va.append(Vertex(proyeksi(R, titikBola(c, e1, e2, u + px, v), o, r), Color::Black));
                va.append(Vertex(proyeksi(R, titikBola(c, e1, e2, u + px, v + px), o, r), Color::Black));
                va.append(Vertex(proyeksi(R, titikBola(c, e1, e2, u, v + px), o, r), Color::Black));
            }
        }
    }
}

PoolBall::PoolBall(float r, Vector2f o, Color color, bool isStriped, int nomor) {
    radius  = r;
    origin  = o;
    striped = isStriped;
    speed   = Vector2f(0.0f, 0.0f);
    number  = nomor;
    active  = true;
    dirty   = true;

    for (int i = 0; i < 9; i++) rot[i] = 0.0f;
    rot[0] = rot[4] = rot[8] = 1.0f;

    stripeColor = color;

    shadow.setRadius(r);
    shadow.setOrigin(r, r);
    shadow.setFillColor(Color(0, 0, 0, 70));
    shadow.setPosition(o + Vector2f(2.5f, 3.5f));

    ball.setRadius(r);
    ball.setOrigin(r, r);
    ball.setPosition(o);
    ball.setOutlineThickness(-0.8f);
    ball.setOutlineColor(Color(0, 0, 0, 70));
    ball.setFillColor(striped ? Color::White : color);

    shine.setRadius(0.26f * r);
    shine.setOrigin(0.26f * r, 0.26f * r);
    shine.setFillColor(Color(255, 255, 255, 170));
    shine.setPosition(o + Vector2f(-0.38f * r, -0.42f * r));

    stripeMesh.setPrimitiveType(Quads);
    markMesh.setPrimitiveType(Quads);
}

void PoolBall::rebuildMarks() {
    stripeMesh.clear();
    markMesh.clear();

    if (striped) {
        const int   PHI   = 24;
        const int   LAPI_BOLAS = 4;
        const float TEPI_BOLA  = 0.55f;

        for (int i = 0; i < PHI; i++) {
            for (int j = 0; j < LAPI_BOLAS; j++) {
                float f0 = 2.0f * PI_BOLA * i / PHI;
                float f1 = 2.0f * PI_BOLA * (i + 1) / PHI;
                float s0 = -TEPI_BOLA + 2.0f * TEPI_BOLA * j / LAPI_BOLAS;
                float s1 = -TEPI_BOLA + 2.0f * TEPI_BOLA * (j + 1) / LAPI_BOLAS;

                float fm = (f0 + f1) / 2.0f;
                float sm = (s0 + s1) / 2.0f;
                float rm = std::sqrt(1.0f - sm * sm);
                if (putar(rot, v3(rm * std::cos(fm), sm, rm * std::sin(fm))).z <= 0.0f) continue;

                float fs[4] = { f0, f1, f1, f0 };
                float ss[4] = { s0, s0, s1, s1 };
                for (int k = 0; k < 4; k++) {
                    float rk = std::sqrt(1.0f - ss[k] * ss[k]);
                    V3 p = v3(rk * std::cos(fs[k]), ss[k], rk * std::sin(fs[k]));
                    stripeMesh.append(Vertex(proyeksi(rot, p, origin, radius), stripeColor));
                }
            }
        }
    }

    if (number > 0) {
        V3 depan  = v3(0.0f, 0.0f, 1.0f);
        V3 belakang = v3(0.0f, 0.0f, -1.0f);
        V3 ex = v3(1.0f, 0.0f, 0.0f);
        V3 exm = v3(-1.0f, 0.0f, 0.0f);
        V3 ey = v3(0.0f, 1.0f, 0.0f);

        tambahLingkaran(markMesh, rot, origin, radius, depan, ex, ey, 0.55f, Color::White);
        tambahAngka(markMesh, rot, origin, radius, depan, ex, ey, number);

        tambahLingkaran(markMesh, rot, origin, radius, belakang, exm, ey, 0.55f, Color::White);
        tambahAngka(markMesh, rot, origin, radius, belakang, exm, ey, number);
    } else {
        V3 titik[4] = {
            normalkan(v3(0.55f, 0.45f, 0.70f)),
            normalkan(v3(-0.55f, -0.45f, 0.70f)),
            normalkan(v3(0.55f, 0.45f, -0.70f)),
            normalkan(v3(-0.55f, -0.45f, -0.70f))
        };
        for (int i = 0; i < 4; i++) {
            V3 c  = titik[i];
            V3 e1 = normalkan(v3(c.z, 0.0f, -c.x));
            V3 e2 = normalkan(v3(-c.x * c.y, c.x * c.x + c.z * c.z, -c.y * c.z));
            tambahLingkaran(markMesh, rot, origin, radius, c, e1, e2, 0.20f, Color(215, 40, 40));
        }
    }

    dirty = false;
}

void PoolBall::roll(float dx, float dy) {
    float jarak = std::sqrt(dx * dx + dy * dy);
    if (jarak < 0.000001f) return;

    float th = jarak / radius;
    float kx = -dy / jarak;
    float ky = dx / jarak;
    float c  = std::cos(th);
    float s  = std::sin(th);
    float t  = 1.0f - c;

    float m[9] = {
        c + t * kx * kx, t * kx * ky,     s * ky,
        t * kx * ky,     c + t * ky * ky, -s * kx,
        -s * ky,         s * kx,          c
    };

    float baru[9];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            baru[i * 3 + j] = m[i * 3] * rot[j]
                            + m[i * 3 + 1] * rot[3 + j]
                            + m[i * 3 + 2] * rot[6 + j];
        }
    }
    for (int i = 0; i < 9; i++) rot[i] = baru[i];

    dirty = true;
}

void PoolBall::render(RenderWindow& window) {
    if (!active) return;
    if (dirty) rebuildMarks();

    window.draw(shadow);
    window.draw(ball);
    if (striped) window.draw(stripeMesh);
    window.draw(markMesh);
    window.draw(shine);
}

void PoolBall::setOrigin(Vector2f o) {
    origin = o;
    shadow.setPosition(origin + Vector2f(2.5f, 3.5f));
    ball.setPosition(origin);
    shine.setPosition(origin + Vector2f(-0.38f * radius, -0.42f * radius));
    dirty = true;
}

void PoolBall::setSpeed(Vector2f s) { speed = s; }

void PoolBall::move(float dt) {
    if (!active || !isMoving()) return;

    Vector2f d = speed * dt;
    roll(d.x, d.y);
    setOrigin(origin + d);

    float v = std::sqrt(speed.x * speed.x + speed.y * speed.y);
    float vBaru = v - FRICTION * dt;

    if (vBaru < MIN_SPEED) {
        speed = Vector2f(0.0f, 0.0f);
    } else {
        speed = speed * (vBaru / v);
    }
}

bool PoolBall::bounceOff(const Cushion& cushion) {
    if (!active) return false;

    float left   = cushion.getOrigin().x;
    float top    = cushion.getOrigin().y;
    float right  = left + cushion.getWidth();
    float bottom = top + cushion.getHeight();

    float cx = origin.x;
    if (cx < left)  cx = left;
    if (cx > right) cx = right;

    float cy = origin.y;
    if (cy < top)    cy = top;
    if (cy > bottom) cy = bottom;

    float dx = origin.x - cx;
    float dy = origin.y - cy;
    float d2 = dx * dx + dy * dy;

    if (d2 >= radius * radius) return false;

    Vector2f normal;
    float push;

    if (d2 > 0.0001f) {
        float d = std::sqrt(d2);
        normal = Vector2f(dx / d, dy / d);
        push   = radius - d;
    } else {
        float toLeft   = origin.x - left;
        float toRight  = right - origin.x;
        float toTop    = origin.y - top;
        float toBottom = bottom - origin.y;

        float m = toLeft;
        normal = Vector2f(-1.0f, 0.0f);
        if (toRight < m)  { m = toRight;  normal = Vector2f(1.0f, 0.0f); }
        if (toTop < m)    { m = toTop;    normal = Vector2f(0.0f, -1.0f); }
        if (toBottom < m) { m = toBottom; normal = Vector2f(0.0f, 1.0f); }
        push = m + radius;
    }

    setOrigin(origin + normal * push);

    float vn = speed.x * normal.x + speed.y * normal.y;
    if (vn < 0.0f) {
        speed = speed - normal * ((1.0f + WALL_BOUNCE) * vn);
    }
    return true;
}

bool PoolBall::collideWith(PoolBall& other) {
    if (!active || !other.active) return false;

    Vector2f diff    = other.origin - origin;
    float    minDist = radius + other.radius;
    float    d2      = diff.x * diff.x + diff.y * diff.y;

    if (d2 >= minDist * minDist) return false;

    float    d = std::sqrt(d2);
    Vector2f normal(1.0f, 0.0f);
    if (d > 0.0001f) normal = Vector2f(diff.x / d, diff.y / d);

    float overlap = minDist - d;
    setOrigin(origin - normal * (overlap / 2.0f));
    other.setOrigin(other.origin + normal * (overlap / 2.0f));

    float vn = (speed.x - other.speed.x) * normal.x
             + (speed.y - other.speed.y) * normal.y;

    if (vn > 0.0f) {
        float impuls = vn * (1.0f + BALL_BOUNCE) / 2.0f;
        speed       = speed - normal * impuls;
        other.speed = other.speed + normal * impuls;
    }
    return true;
}

Vector2f PoolBall::getOrigin()  const { return origin; }
Vector2f PoolBall::getSpeed()   const { return speed; }
bool     PoolBall::isMoving()   const { return active && (speed.x != 0.0f || speed.y != 0.0f); }
bool     PoolBall::isActive()   const { return active; }
void     PoolBall::setActive(bool a) {
    active = a;
    if (!active) speed = Vector2f(0.0f, 0.0f);
}
float    PoolBall::getRadius()  const { return radius; }
bool     PoolBall::isStriped()  const { return striped; }
int      PoolBall::getNumber()  const { return number; }
