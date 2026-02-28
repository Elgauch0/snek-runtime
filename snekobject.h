#pragma once
#include <stdlib.h>
typedef struct SnekObject;

typedef struct
{
    SnekObject *x;
    SnekObject *y;
    SnekObject *z;
} VECTOR3;

typedef struct
{
    size_t size;
    SnekObject **elements;

} Array;

typedef enum
{
    INTEGER,
    FLOAT,
    STRING,
    VEC3,
    ARRAY,
} SnekObjectKind;

typedef union
{
    int v_int;
    float v_float;
    char *v_string;
    VECTOR3 v_vector3;
    Array v_array;

} SnekObjectData;

typedef struct
{
    SnekObjectKind kind;
    SnekObjectData data;
    int refcount;

} SnekObject;

SnekObject *new_snek_integer(int value);
SnekObject *new_snek_float(float value);
SnekObject *new_snek_string(char *value);
SnekObject *new_snek_vector3(SnekObject *x, SnekObject *y, SnekObject *z);
SnekObject *new_snek_array(size_t size);
int snek_length(SnekObject *obj);
SnekObject *snek_add(SnekObject *a, SnekObject *b);