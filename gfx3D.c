#include "gfx3D.h"
#include <stdlib.h>

static inline Vec3 sumVec3(Vec3 a, Vec3 b) {
    Vec3 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    return out;
}

//returns a Vec3 with zero'd values.
static inline Vec3 zeroVec3(void) {
    Vec3 out;
    out.x = 0;
    out.y = 0;
    out.z = 0;
    return out;
}

static inline Quat zeroQuat(void) {
    Quat out;
    out.w = 0;
    out.x = 0;
    out.y = 0;
    out.z = 0;
    return out;
}

Obj3D* gfx3DCreateEmptyObj(void) {
    Obj3D* o = malloc(sizeof(Obj3D));
    if(!o) return NULL;
    o->mesh.tri_count = 0;
    o->mesh.triangles = NULL;
    o->transform.angle = zeroQuat();
    o->transform.pos = zeroVec3();
    return o; 
}

Obj3D* gfx3DCreateCube(float size, Transform t, Transform* parent) {
    Mesh mesh;
    float hsize = size/2;
    mesh.tri_count = 12;
    mesh.triangles = malloc(mesh.tri_count * sizeof(Triangle));
    if(!mesh.triangles) return NULL;
    Vec3 v[8];
    //create verticies of cube
    for(int i = 0; i < 8; i++) {
        v[i].x = (i & 1) ? hsize : -hsize;
        v[i].y = (i & 2) ? hsize : -hsize;
        v[i].z = (i & 4) ? hsize : -hsize;
    }
    // The 6 faces, each listing 4 vertex indices in counter-clockwise order
    static const int faces[6][4] = {
        {0, 4, 6, 2}, // -X (Left)
        {1, 3, 7, 5}, // +X (Right)
        {0, 1, 5, 4}, // -Y (Bottom)
        {2, 6, 7, 3}, // +Y (Top)
        {0, 2, 3, 1}, // -Z (Back)
        {4, 5, 7, 6}  // +Z (Front)
    };
    // for each face, set the vertex of a triangle to 3 of the verticies
    // of the faces (0,1,2 or 2,3,0)
    for (int f = 0; f < 6; f++) {
        Vec3 p0 = v[faces[f][0]];
        Vec3 p1 = v[faces[f][1]];
        Vec3 p2 = v[faces[f][2]];
        Vec3 p3 = v[faces[f][3]];
        mesh.triangles[f * 2] = (Triangle){{ p0, p1, p2 }};
        mesh.triangles[f * 2 + 1] = (Triangle){{ p2, p3, p0 }};
    }
    Obj3D* cube = malloc(sizeof(Obj3D));
    if(!cube) {
        free(mesh.triangles);
        return NULL;
    }
    cube->transform = t;
    cube->parent = parent;
    cube->mesh = mesh;
    return cube;
}
