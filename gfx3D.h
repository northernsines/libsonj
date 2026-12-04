#ifndef GFX3D_H
#define GFX3D_H

#include <stddef.h>


//3 floating point values. Most often used for representing 3D coordinates.
typedef struct {
    float x,y,z;
}Vec3;

//Euler angles, a human-readable way to store rotation.
typedef struct {
    float yaw, pitch, roll;
}Euler;

//A quaternion, a 4d value for storing rotation, more efficient to use
//under the hood for interpolation math.
typedef struct {
    float w, x, y, z;
}Quat;

//A component that represents an object's positional information.
typedef struct {
    Vec3 pos;
    Quat angle;
}Transform;

//A triangle, three verticies.
typedef struct {
    Vec3 v[3];
} Triangle;

//A component that represent's an object's shape and form. 
//A collection of triangles that create a surface.
typedef struct {
    Triangle* triangles;
    size_t tri_count;
}Mesh;

//A psuedo-object for viewing 3 dimension space
typedef struct{
    Transform transform;
    Transform *parent;
    float fov;
}Camera;

//A 3-dimensional object that can have various components.
typedef struct {
    Mesh mesh;
    Transform transform;
    Transform *parent;
}Obj3D;

//Returns a ptr to a zero-initialized object
//Returns NULL on fail
//WARNING: mesh.triangles is a NULL pointer. Init the mesh before use.
Obj3D* gfx3dCreateEmptyObj(void);

//Returns a ptr to an allocated cube of full-size `size`.
//Returns NULL on fail.
Obj3D* gfx3dCreateCube(float size, Transform t, Transform *parent);
#endif