#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Dot {
    int type;
    float x, y;
};

struct Line {
    int type;
    float x1, y1, x2, y2;
};

struct Triangle {
    int type;
    float x1, y1, x2, y2, x3, y3;
};

struct Square {
    int type;
    float x, y, side;
};

struct Rectangle {
    int type;
    float x, y, width, height;
};

float distanceBetween(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;

    return sqrtf(dx * dx + dy * dy);
}

/* 1 = area, 2 = perimeter or length, 3 = distance from origin.
   For distance, use the first point or the stored corner. */
float calculateProperty(void *shapePtr, int propertyType)
{
    if (shapePtr == NULL) {
        return 0;
    }

    /* The first member of every shape is its integer type. */
    switch (*(int *)shapePtr) {
        case 0: {
            struct Dot *dot = (struct Dot *)shapePtr;

            if (propertyType == 3) {
                return distanceBetween(0, 0, dot->x, dot->y);
            }
            break;
        }
        case 1: {
            struct Line *line = (struct Line *)shapePtr;

            if (propertyType == 2) {
                return distanceBetween(line->x1, line->y1, line->x2, line->y2);
            }
            if (propertyType == 3) {
                return distanceBetween(0, 0, line->x1, line->y1);
            }
            break;
        }
        case 2: {
            struct Triangle *t = (struct Triangle *)shapePtr;
            float first, second, third;

            if (propertyType == 1) {
                /* The coordinate formula gives twice the triangle area. */
                float twiceArea = (t->x2 - t->x1) * (t->y3 - t->y1)
                                - (t->x3 - t->x1) * (t->y2 - t->y1);
                return fabsf(twiceArea) / 2;
            }
            if (propertyType == 2) {
                first = distanceBetween(t->x1, t->y1, t->x2, t->y2);
                second = distanceBetween(t->x2, t->y2, t->x3, t->y3);
                third = distanceBetween(t->x3, t->y3, t->x1, t->y1);
                return first + second + third;
            }
            if (propertyType == 3) {
                return distanceBetween(0, 0, t->x1, t->y1);
            }
            break;
        }
        case 3: {
            struct Square *square = (struct Square *)shapePtr;

            if (propertyType == 1) {
                return square->side * square->side;
            }
            if (propertyType == 2) {
                return 4 * square->side;
            }
            if (propertyType == 3) {
                return distanceBetween(0, 0, square->x, square->y);
            }
            break;
        }
        case 4: {
            struct Rectangle *rect = (struct Rectangle *)shapePtr;

            if (propertyType == 1) {
                return rect->width * rect->height;
            }
            if (propertyType == 2) {
                return 2 * (rect->width + rect->height);
            }
            if (propertyType == 3) {
                return distanceBetween(0, 0, rect->x, rect->y);
            }
            break;
        }
    }

    /* A dot has zero area and length, and a line has zero area. */
    return 0;
}

int main(void)
{
    struct Dot dotData = {0, 3, 4};
    struct Line lineData = {1, 1, 1, 4, 5};
    struct Triangle triangleData = {2, 1, 0, 5, 0, 1, 3};
    struct Square squareData = {3, 2, 0, 5};
    struct Rectangle rectangleData = {4, 0, 3, 6, 4};

    struct Dot *dot = malloc(sizeof(struct Dot));
    struct Line *line = malloc(sizeof(struct Line));
    struct Triangle *triangle = malloc(sizeof(struct Triangle));
    struct Square *square = malloc(sizeof(struct Square));
    struct Rectangle *rectangle = malloc(sizeof(struct Rectangle));

    void *shapes[5] = {dot, line, triangle, square, rectangle};
    char names[5][10] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};
    int i, j;

    for (i = 0; i < 5; i++) {
        if (shapes[i] == NULL) {
            printf("Could not allocate memory for the shapes.\n");
            for (j = 0; j < 5; j++) {
                free(shapes[j]);
            }
            return 1;
        }
    }

    *dot = dotData;
    *line = lineData;
    *triangle = triangleData;
    *square = squareData;
    *rectangle = rectangleData;

    printf("%-12s %8s %12s %10s\n",
           "Shape", "Area", "Perim/Length", "Origin");
    for (i = 0; i < 5; i++) {
        printf("%-12s %8.2f %12.2f %10.2f\n", names[i],
               calculateProperty(shapes[i], 1),
               calculateProperty(shapes[i], 2),
               calculateProperty(shapes[i], 3));
        free(shapes[i]);
    }

    return 0;
}
