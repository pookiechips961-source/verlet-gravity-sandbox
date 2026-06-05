#include <iostream>
#include <string>
#include <cmath>
#include "raylib.h"

const int screenHeight = 720;
const int screenWidth = 1280;
const int FPS = 60;
const double dt = (double)1 / FPS;
const double base_g = 981.6;
Vector2 g = {0, 981.6};

Vector2 operator+(const Vector2& a, const Vector2& b) {return { a.x + b.x, a.y + b.y };}
Vector2 operator-(const Vector2& a, const Vector2& b) {return { a.x - b.x, a.y - b.y };}
Vector2 operator*(const Vector2& v, double scalar) {return { (float)(v.x * scalar), (float)(v.y * scalar) };}
Vector2 operator/(const Vector2& v, double scalar) {return { (float)(v.x/scalar), (float) (v.y/scalar)};}
Vector2& operator+=(Vector2& a, const Vector2& b) {a.x += b.x; a.y += b.y; return a;}

double dot(Vector2 a, Vector2 b)
{
    return a.x * b.x + a.y * b.y;
}

Vector2 verlet(Vector2 x_prev, Vector2 x_curr, Vector2 a)
{
    return (x_curr * 2 - x_prev + a * dt * dt);
}

class ball
{
    public:
        float radius = 10.0;
        Vector2 pos0;
        Vector2 pos1;
        Vector2 vel;
    
        ball(double x0, double y0, double vx0, double vy0)
        {
            pos1.x = x0;
            pos1.y = y0;
            vel.x = vx0;
            vel.y = vy0;
            pos0.x = x0 - vx0 * dt;
            pos0.y = y0 - vy0 * dt;
        }
    
        void update()
        {
            Vector2 temp = pos1;
            pos1 = verlet(pos0, pos1, g);
            pos0 = temp;
            vel = (pos1 - pos0) / dt;
        }
    
        void collision(Vector2 surface_pos, Vector2 surface_n, double e)
        {
            double dist = dot(pos1 - surface_pos, surface_n);
            if(dist < radius)
            {
                vel = (pos1 - pos0)/dt;
                double VdotN = dot(vel, surface_n); 
            
                if(VdotN < 0)
                {
                    vel += surface_n * (VdotN * -(1+e));
                }
                Vector2 Vpenetration = surface_n * (radius - dist);
            
            
                pos1 += Vpenetration;
            
                pos0 = pos1 - vel * dt;
            }
        }
};

int main()
{
    ball b1(screenWidth/2, 0, 0, 0);

    Vector2 ground_pos = {0, screenHeight * 0.9};
    Vector2 ground_n = {0, -1};
    Vector2 ground_size = {screenWidth, screenHeight * 0.1};

    Vector2 rightwall_pos = {screenWidth * 0.9, 0};
    Vector2 rightwall_n = {-1, 0};
    Vector2 rightwall_size = {screenWidth*0.1, screenHeight * 0.9};

    Vector2 ceil_drawpos = {0, 0};
    Vector2 ceil_pos = {0, screenHeight * 0.1};
    Vector2 ceil_n = {0, 1};
    Vector2 ceil_size = {screenWidth, screenHeight * 0.1};

    Vector2 leftwall_drawpos = {0, 0};
    Vector2 leftwall_pos = {screenWidth * 0.1 , 0};
    Vector2 leftwall_n = {1, 0};
    Vector2 leftwall_size = {screenWidth*0.1, screenHeight * 0.9};

    double angle = 0;
    double ang_vel = 0.5;

    InitWindow(screenWidth, screenHeight, "bounce");
    SetTargetFPS(FPS);

    while (!WindowShouldClose())
    {
        Vector2 root = {(float)screenWidth * 0.5, (float)screenHeight * 0.5};
        Vector2 tip = {((float)screenWidth * 0.5f) + 50.0f * (float) sin(angle), ((float)screenHeight * 0.5f) + 50.0f * (float) cos(angle)};

        BeginDrawing();
            ClearBackground(BLACK);
            DrawCircleV(b1.pos1, b1.radius, BLUE);
            DrawRectangleV(ground_pos, ground_size, WHITE);
            DrawRectangleV(rightwall_pos, rightwall_size, WHITE);
            DrawRectangleV(ceil_drawpos, ceil_size, WHITE);
            DrawRectangleV(leftwall_drawpos, leftwall_size, WHITE);
            DrawLineEx(root, tip, 5, YELLOW);
            DrawFPS(10, 10);
        EndDrawing();


        b1.update();
        angle += ang_vel * dt;
        g.x = sin(angle) * base_g;
        g.y = cos(angle) * base_g;
        b1.collision(rightwall_pos, rightwall_n, 0.9);
        b1.collision(ceil_pos, ceil_n, 0.9);
        b1.collision(leftwall_pos, leftwall_n, 0.9);
        b1.collision(ground_pos, ground_n, 0.9);
    }

    CloseWindow();
    return 0;
}
