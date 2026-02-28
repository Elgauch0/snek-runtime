#include "snekobject.h"
#include <stdbool.h>

SnekObject *new_snek_object()
{
    SnekObject *obj = calloc(sizeof(SnekObject), 1);
    if (!obj)
        return NULL;
    obj->refcount = 1;
    return obj;
}
SnekObject *new_snek_integer(int value)
{
    SnekObject *obj = malloc(sizeof(SnekObject));
    if (!obj)
        return NULL;

    obj->kind = INTEGER;
    obj->data.v_int = value;
    return obj;
}
SnekObject *new_snek_float(float value)
{
    SnekObject *obj = malloc(sizeof(SnekObject));
    if (!obj)
        return NULL;
    obj->kind = FLOAT;
    obj->data.v_float = value;
    return obj;
}
SnekObject *new_snek_string(char *value)
{
    SnekObject *obj = malloc(sizeof(SnekObject));
    if (!obj)
        return NULL;

    char *ptr = malloc(strlen(value) + 1);
    if (!ptr)
    {
        free(obj);
        return NULL;
    }
    strcpy(ptr, value);
    obj->kind = STRING;
    obj->data.v_string = ptr;
    return obj;
}
SnekObject *new_snek_vector3(SnekObject *x, SnekObject *y, SnekObject *z)
{

    if (!x || !y || !z)
        return NULL;

    SnekObject *obj = malloc(sizeof(SnekObject));
    if (!obj)
        return NULL;

    obj->kind = VEC3;
    refcount_inc(x);
    refcount_inc(y);
    refcount_inc(z);
    obj->data.v_vector3.x = x;
    obj->data.v_vector3.y = y;
    obj->data.v_vector3.z = z;

    return obj;
}
SnekObject *new_snek_array(size_t size)
{

    SnekObject *obj = malloc(sizeof(SnekObject));
    if (!obj)
    {
        return NULL;
    }

    SnekObject **ptr = calloc(size, sizeof(SnekObject *));
    if (!ptr)
    {
        free(obj);
        return NULL;
    }
    obj->kind = ARRAY;
    obj->data.v_array.elements = ptr;
    obj->data.v_array.size = size;
    return obj;
}

void refcount_inc(SnekObject *obj)
{
    if (!obj)
        return NULL;
    obj->refcount++;
}

void refcount_dec(SnekObject *obj)
{
    if (!obj)
        return NULL;
    obj->refcount--;
    if (!obj->refcount)
    {
        refcount_free(obj);
    }
}

void refcount_free(SnekObject *obj)
{
    if (!obj)
        return NULL;

    switch (obj->kind)
    {
    case STRING:
        free(obj->data.v_string);
        free(obj);
        break;
    case VEC3:
        refcount_dec(obj->data.v_vector3.x);
        refcount_dec(obj->data.v_vector3.y);
        refcount_dec(obj->data.v_vector3.z);
    case ARRAY:
        for (int i = 0; i < obj->data.v_array.size; i++)
        {
            refcount_dec(obj->data.v_array.elements[i]);
        }
        free(obj->data.v_array.elements);
        break;
    case INTEGER:
    case FLOAT:

    default:
        return NULL;
    }
    free(obj);
}

bool snek_array_set(SnekObject *snek_obj, size_t index, SnekObject *value)
{
    if (!snek_obj || !value)
        return false;
    if (snek_obj->kind != ARRAY)
        return false;
    if (snek_obj->data.v_array.size <= index)
        return false;
    refcount_inc(value);
    if (snek_obj->data.v_array.elements[index])
    {
        refcount_dec(snek_obj->data.v_array.elements[index]);
    }
    snek_obj->data.v_array.elements[index] = value;

    return true;
}

SnekObject *snek_array_get(SnekObject *snek_obj, size_t index)
{

    if (!snek_obj)
        return NULL;
    if (snek_obj->kind != ARRAY)
        return NULL;
    if (snek_obj->data.v_array.size <= index)
        return NULL;

    return snek_obj->data.v_array.elements[index];
}

int snek_length(SnekObject *obj)
{

    if (obj == NULL)
    {
        return -1;
    }

    switch (obj->kind)
    {
    case INTEGER:
        return 1;
    case FLOAT:
        return 1;
    case STRING:
        return strlen(obj->data.v_string);
    case VEC3:
        return 3;
    case ARRAY:
        return obj->data.v_array.size;
    default:
        return -1;
    }
}

SnekObject *snek_add(SnekObject *a, SnekObject *b)
{
    if (!a || !b)
        return NULL;

    switch (a->kind)
    {
    case INTEGER:
        switch (b->kind)
        {
        case INTEGER:
            return new_snek_integer(a->data.v_int + b->data.v_int);
        case FLOAT:
            return new_snek_float(a->data.v_int + b->data.v_float);
        default:
            return NULL;
        }

    case FLOAT:
        switch (b->kind)
        {
        case INTEGER:
            return new_snek_float(a->data.v_float + b->data.v_int);
        case FLOAT:
            return new_snek_float(a->data.v_float + b->data.v_float);

        default:
            return NULL;
        }
    case STRING:
        switch (b->kind)
        {
        case STRING:
        {
            int length = strlen(a->data.v_string) + strlen(b->data.v_string) + 1;
            char *ptr = calloc(sizeof(char), length);
            if (!ptr)
                return NULL;
            strcat(ptr, a->data.v_string);
            strcat(ptr, b->data.v_string);
            SnekObject *obj = new_snek_string(ptr);
            free(ptr);
            return obj;
        }

        default:
            return NULL;
        }

    case VEC3:
        switch (b->kind)
        {
        case VEC3:
        {
            SnekObject *x = snek_add(a->data.v_vector3.x, b->data.v_vector3.x);
            SnekObject *y = snek_add(a->data.v_vector3.y, b->data.v_vector3.y);
            SnekObject *z = snek_add(a->data.v_vector3.z, b->data.v_vector3.z);
            if (!x || !y || !z)
                return NULL;
            return new_snek_vector3(x, y, z);
        }

        default:
            return NULL;
        }
    case ARRAY:
        switch (b->kind)
        {
        case ARRAY:
        {

            SnekObject *obj = new_snek_array(a->data.v_array.size + b->data.v_array.size);

            for (int i = 0; i < a->data.v_array.size; i++)
            {
                snek_array_set(obj, i, a->data.v_array.elements[i]);
            };

            for (int i = 0; i < a->data.v_array.size; i++)
            {
                snek_array_set(obj, i + a->data.v_array.size, b->data.v_array.elements[i]);
            };
            return obj;
        }

        default:
            return NULL;
        }

    default:
        return NULL;
    }
}
