#include <stdio.h>
#include <math.h>

#include "raylib.h"

typedef struct Line
{
    Vector2 start;
    Vector2 end;
} Line;

float degreesToRad(float degrees)
{
    return degrees * M_PI / 180.0;
}

// https://en.wikipedia.org/wiki/Line–line_intersection#Given_two_points_on_each_line_segment
// this is so fun
bool pointLineSegmentsIntersect(Line first, Line second, Vector2 *res)
{   
    float t = ((first.start.x - second.start.x) * (second.start.y - second.end.y) - (first.start.y - second.start.y) * (second.start.x - second.end.x)) / ((first.start.x - first.end.x) * (second.start.y - second.end.y) - (first.start.y - first.end.y) * (second.start.x - second.end.x));
    float u = -((first.start.x - first.end.x) * (first.start.y - second.start.y) - (first.start.y - first.end.y) * (first.start.x - second.start.x)) / ((first.start.x - first.end.x) * (second.start.y - second.end.y) - (first.start.y - first.end.y) * (second.start.x - second.end.x));
    
    if (!(t >= 0 && t <= 1 && u >= 0 && u <= 1))
        return false;
    
    Vector2 temp = {first.start.x + t * (first.end.x - first.start.x), first.start.y + t * (first.end.y - first.start.y)};
    *res = temp;

    return true;
}

float pointsDistance(Vector2 first, Vector2 second)
{
    return sqrt((second.x - first.x) * (second.x - first.x) + (second.y - first.y) * (second.y - first.y));
}

void getRecLineIntersection(Rectangle rec, Line line, Vector2 *res)
{
    Line topLine = {{rec.x, rec.y}, {rec.x + rec.width, rec.y}};
    Line leftLine = {{rec.x, rec.y}, {rec.x, rec.y + rec.height}};
    Line bottomLine = {{rec.x, rec.y + rec.height}, {rec.x + rec.width, rec.y + rec.height}};
    Line rightLine = {{rec.x + rec.width, rec.y}, {rec.x + rec.width, rec.y + rec.height}};

    Vector2 intersections[4];
    int len = 0;

    Vector2 temp;
    if (pointLineSegmentsIntersect(line, topLine, &temp))
        intersections[len++] = temp;
    if (pointLineSegmentsIntersect(line, leftLine, &temp))
        intersections[len++] = temp;
    if (pointLineSegmentsIntersect(line, bottomLine, &temp))
        intersections[len++] = temp;
    if (pointLineSegmentsIntersect(line, rightLine, &temp))
        intersections[len++] = temp;

    if (!len)
        return;

    // now find the closest point
    float minDist = pointsDistance(intersections[0], line.start);
    Vector2 foundPoint = intersections[0];
    for (int i = 0; i < len; i++)
    {
        float dist = pointsDistance(intersections[i], line.start);
        if (dist < minDist)
        {
            minDist = dist;
            foundPoint = intersections[i];
        }
    }

    *res = foundPoint;
}

int main(void)
{
    InitWindow(1000, 1000, "ray casting");

    Vector2 mousePosition;

    Rectangle rectangles[100];
    size_t recLen = 0;

    bool wasButtonPressed = false;
    Vector2 firstPos;

    while (!WindowShouldClose())
    {
        mousePosition = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            if (wasButtonPressed)
            {
                Vector2 secondPos = mousePosition;

                float width = fabs(firstPos.x - secondPos.x);
                float height = fabs(firstPos.y - secondPos.y);

                if (firstPos.x > secondPos.x)
                    firstPos.x = secondPos.x;

                if (firstPos.y > secondPos.y)
                    firstPos.y = secondPos.y;

                Rectangle new = {firstPos.x, firstPos.y, width, height};
                rectangles[recLen++] = new;

                wasButtonPressed = false;
            }
            else
            {
                wasButtonPressed = true;
                firstPos = mousePosition;
            }
        }

        BeginDrawing();
            ClearBackground(BLACK);

            float degrees = 1440;
                
            for (int i = 0; i <= degrees; i++) {
                float r = 100000;

                float newX = mousePosition.x + r * sin(degreesToRad(i * 360 / degrees));
                float newY = mousePosition.y + r * cos(degreesToRad(i * 360 / degrees));

                Line line = {{mousePosition.x, mousePosition.y}, {newX, newY}};
                Vector2 res = {newX, newY};

                float closest = -1;
                Vector2 closestPoint;
                for (int i = 0; i < recLen; i++)
                {
                    getRecLineIntersection(rectangles[i], line, &res);
                    Vector2 mousePos = mousePosition;
                    float curDist = pointsDistance(res, mousePos);
                    if (closest == -1 || closest > curDist)
                    {
                        closest = curDist;
                        closestPoint = res;
                    }

                    DrawRectangleRec(rectangles[i], GREEN);
                }

                if (closest >= 0)
                    res = closestPoint;

                DrawLine(mousePosition.x, mousePosition.y, res.x, res.y, YELLOW);
                DrawCircle(res.x, res.y, 2, RED);
            }

            DrawCircle(mousePosition.x, mousePosition.y, 12.5, VIOLET);

            DrawText(TextFormat("%i", GetFPS()), 10, 10, 20, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
