/*Name:Hamid Awais Roll Number:BSCS26034*/
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; 
int shapeKind = 0;    
void fill_canvas(Picture& img, int r, int g, int b)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
}
void put_pixel(Picture& img, int x, int y, int r, int g, int b)
{
    if (x >= 0 && x < img.W && y >= 0 && y < img.H)
    {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}
void line(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b)
{
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = dx;
    if (steps < 0)
    {
        steps = -steps;
    }
    int absdy = dy;
    if (absdy < 0)
    {
        absdy = -absdy;
    }
    if (absdy > steps)
    {
        steps = absdy;
    }
    if (steps == 0)
    {
        put_pixel(img, x1, y1, r, g, b);
        return;
    }
    int i = 0;
    while (i <= steps)
    {
        int x = x1 + dx * i / steps;
        int y = y1 + dy * i / steps;
        put_pixel(img, x, y, r, g, b);
        i++;
    }
}
void rectangle(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b, bool filled)
{
    if (x1 > x2)
    {
        int t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2)
    {
        int t = y1;
        y1 = y2;
        y2 = t;
    }
    int y = y1;
    while (y <= y2)
    {
        int x = x1;
        while (x <= x2)
        {
            if (filled || x == x1 || x == x2 || y == y1 || y == y2)
            {
                put_pixel(img, x, y, r, g, b);
            }
            x++;
        }
        y++;
    }
}
int find_radius(int dx, int dy)
{
    int d2 = dx * dx + dy * dy;
    int radius = 0;
    while (radius * radius < d2)
    {
        radius++;
    }
    return radius;
}
void circle(Picture& img, int cx, int cy, int radius, int r, int g, int b, bool filled)
{
    int y = cy - radius;
    while (y <= cy + radius)
    {
        int x = cx - radius;
        while (x <= cx + radius)
        {
            int dx = x - cx;
            int dy = y - cy;
            int d2 = dx * dx + dy * dy;
            if (d2 <= radius * radius)
            {
                if (filled || d2 >= (radius - 1) * (radius - 1))
                {
                    put_pixel(img, x, y, r, g, b);
                }
            }
            x++;
        }
        y++;
    }
}
int smallest(int a, int b, int c)
{
    int m = a;
    if (b < m)
    {
        m = b;
    }
    if (c < m)
    {
        m = c;
    }
    return m;
}

int biggest(int a, int b, int c)
{
    int m = a;
    if (b > m)
    {
        m = b;
    }
    if (c > m)
    {
        m = c;
    }
    return m;
}
int side(int ax, int ay, int bx, int by, int px, int py)
{
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}
void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, int r, int g, int b, bool filled)
{
    if (!filled)
    {
        line(img, x1, y1, x2, y2, r, g, b);
        line(img, x2, y2, x3, y3, r, g, b);
        line(img, x3, y3, x1, y1, r, g, b);
        return;
    }
    int top = smallest(y1, y2, y3);
    int bottom = biggest(y1, y2, y3);
    int left = smallest(x1, x2, x3);
    int right = biggest(x1, x2, x3);
    int y = top;
    while (y <= bottom)
    {
        int x = left;
        while (x <= right)
        {
            int s1 = side(x1, y1, x2, y2, x, y);
            int s2 = side(x2, y2, x3, y3, x, y);
            int s3 = side(x3, y3, x1, y1, x, y);
            if ((s1 >= 0 && s2 >= 0 && s3 >= 0) || (s1 <= 0 && s2 <= 0 && s3 <= 0))
            {
                put_pixel(img, x, y, r, g, b);
            }
            x++;
        }
        y++;
    }
}
void arc(Picture& img, int cx, int cy, int radius, int part, int r, int g, int b)
{
    int y = cy - radius;
    while (y <= cy + radius)
    {
        int x = cx - radius;
        while (x <= cx + radius)
        {
            int dx = x - cx;
            int dy = y - cy;
            int d2 = dx * dx + dy * dy;
            if (d2 <= radius * radius && d2 >= (radius - 1) * (radius - 1))
            {
                bool keep = false;
                if (part == 0 && y <= cy)
                {
                    keep = true;
                }
                if (part == 1 && y >= cy)
                {
                    keep = true;
                }
                if (part == 2 && x <= cx)
                {
                    keep = true;
                }
                if (part == 3 && x >= cx)
                {
                    keep = true;
                }
                if (keep)
                {
                    put_pixel(img, x, y, r, g, b);
                }
            }
            x++;
        }
        y++;
    }
}
void shape(Picture& img, int cx, int cy, int radius, int kind, int r, int g, int b, bool filled)
{
    int shape_count[3] = { 4, 6, 10 };
    int shape_x[3][10] =
    {
        { 0, 100, 0, -100, 0, 0, 0, 0, 0, 0 },
        { 100, 50, -50, -100, -50, 50, 0, 0, 0, 0 },
        { 0, 24, 95, 38, 59, 0, -59, -38, -95, -24 }
    };
    int shape_y[3][10] =
    {
        { -100, 0, 100, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 87, 87, 0, -87, -87, 0, 0, 0, 0 },
        { -100, -32, -31, 12, 81, 40, 81, 12, -31, -32 }
    };
    int count = shape_count[kind];
    int i = 0;
    while (i < count)
    {
        int next = (i + 1) % count;
        int x1 = cx + radius * shape_x[kind][i] / 100;
        int y1 = cy + radius * shape_y[kind][i] / 100;
        int x2 = cx + radius * shape_x[kind][next] / 100;
        int y2 = cy + radius * shape_y[kind][next] / 100;
        if (filled)
        {
            triangle(img, cx, cy, x1, y1, x2, y2, r, g, b, true);
        }
        else
        {
            line(img, x1, y1, x2, y2, r, g, b);
        }
        i++;
    }
}
int main() {
    int brushr = 0;
    int brushg = 0;
    int brushb = 0;
    bool lineStarted = false;
    int linex = 0;
    int liney = 0;
    int tool = 0;
    bool fill_shapes = false;
    bool secondPoint = false;
    int trix = 0;
    int triy = 0;
    img.W = 400;
    img.H = 300;
    fill_canvas(img, 255, 255, 255);
    cout << "===== PAINT CONTROLS =====\n";
    cout << "Left mouse (hold): paint with the brush\n";
    cout << "Colors: 1 black | 2 red | 3 green | 4 blue | 5 eraser \n";
    cout << "L: line tool (right click twice)\n";
    cout << "R: rectangle tool (right click twice, opposite corners)\n";
    cout << "C: circle tool (right click the center then a point on the edge)\n";
    cout << "T: triangle tool (right click three times one for each corner)\n";
    cout << "A: arc tool (right click the center, then click above below left or right of it)\n";
    cout << "S: shape tool (press S again for diamond, hexagon, star)\n";
    cout << "F: switch shapes between outline and filled\n";
    cout << "Q: quit\n";
    cout << "==========================\n";
    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   
        }
        if (is_key_pressed('1'))
        {
            brushr = 0;
            brushg = 0;
            brushb = 0;
        }
        if (is_key_pressed('2'))
        {
            brushr = 220;
            brushg = 40;
            brushb = 40;
        }
        if (is_key_pressed('3'))
        {
            brushr = 40;
            brushg = 180;
            brushb = 60;
        }
        if (is_key_pressed('4'))
        {
            brushr = 40;
            brushg = 80;
            brushb = 220;
        }
        if (is_key_pressed('L'))
        {
            tool = 0;
            lineStarted = false;
        }
        if (is_key_pressed('R'))
        {
            tool = 1;
            lineStarted = false;
        }
        if (is_key_pressed('C'))
        {
            tool = 2;
            lineStarted = false;
        }
        if (is_key_pressed('T'))
        {
            tool = 3;
            lineStarted = false;
            secondPoint = false;
        }
        if (is_key_pressed('A'))
        {
            tool = 4;
            lineStarted = false;
        }
        if (is_key_pressed('S'))
        {
            if (tool == 5)
            {
                shapeKind = (shapeKind + 1) % 3;
            }
            tool = 5;
            lineStarted = false;
            if (shapeKind == 0)
            {
                cout << "Shape:diamond\n";
            }
            else if (shapeKind == 1)
            {
                cout << "Shape:hexagon\n";
            }
            else
            {
                cout << "Shape:star\n";
            }
        }
        if (is_key_pressed('F'))
        {
            fill_shapes = !fill_shapes;
        }
        if (is_key_pressed('5'))
        {
            brushr = 255;
            brushg = 255;
            brushb = 255;
        }
        if (is_mouse_right_pressed())
        {
            Position pos = get_mouse_pos();
            if (!lineStarted)
            {
                linex = pos.x;
                liney = pos.y;
                lineStarted = true;
            }
            else if (tool == 3 && !secondPoint)
            {
                trix = pos.x;
                triy = pos.y;
                secondPoint = true;
            }
            else
            {
                if (tool == 0)
                {
                    line(img, linex, liney, pos.x, pos.y, brushr, brushg, brushb);
                }
                else if (tool == 1)
                {
                    rectangle(img, linex, liney, pos.x, pos.y, brushr, brushg, brushb, fill_shapes);
                }
                else if (tool == 2)
                {
                    int radius = find_radius(pos.x - linex, pos.y - liney);
                    circle(img, linex, liney, radius, brushr, brushg, brushb, fill_shapes);
                }
                else if (tool == 3)
                {
                    triangle(img, linex, liney, trix, triy, pos.x, pos.y, brushr, brushg, brushb, fill_shapes);
                }
                else if (tool == 4)
                {
                    int dx = pos.x - linex;
                    int dy = pos.y - liney;
                    int radius = find_radius(dx, dy);
                    int absdx = dx;
                    if (absdx < 0)
                    {
                        absdx = -absdx;
                    }
                    int absdy = dy;
                    if (absdy < 0)
                    {
                        absdy = -absdy;
                    }
                    int part = 3;
                    if (absdy >= absdx)
                    {
                        if (dy < 0)
                        {
                            part = 0;
                        }
                        else
                        {
                            part = 1;
                        }
                    }
                    else if (dx < 0)
                    {
                        part = 2;
                    }
                    arc(img, linex, liney, radius, part, brushr, brushg, brushb);
                }
                else
                {
                    int radius = find_radius(pos.x - linex, pos.y - liney);
                    shape(img, linex, liney, radius, shapeKind, brushr, brushg, brushb, fill_shapes);
                }
                lineStarted = false;
                secondPoint = false;
            }
        }
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = brushr;
                        img.pic[py][px][1] = brushg;
                        img.pic[py][px][2] = brushb;
                    }
                    dx++;
                }
                dy++;
            }
        }
    }
    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/