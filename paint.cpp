/*Name:Hamid Awais Roll Number:BSCS26034*/
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
int brushr = 0;
int brushg = 0;
int brushb = 0;
bool lineStarted = false;
int linex = 0;
int liney = 0;
int tool = 0;              
bool fill_shapes = false;  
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
int main() {
    img.W = 400;
    img.H = 300;
    fill_canvas(img, 255, 255, 255);
    cout << "Hold left mouse: paint\n";
    cout << "1 black | 2 red | 3 green | 4 blue | 5 eraser (white)\n";
    cout << "L: line tool | R: rectangle tool | F: filled or outline\n";
    cout << "Right click twice: draw a line or rectangle between the two points\n";
    cout << "Q: quit\n";
    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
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
            else
            {
                line(img, linex, liney, pos.x, pos.y, brushr, brushg, brushb);
                if (tool == 0)
                {
                    line(img, linex, liney, pos.x, pos.y, brushr, brushg, brushb);
                }
         
            else
                {
                    rectangle(img, linex, liney, pos.x, pos.y, brushr, brushg, brushb, fill_shapes);
                }
                lineStarted = false;
            }
        }
        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }
        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();
            // 5x5 patch (25 pixels around cursor), clamped to image bounds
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