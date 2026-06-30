#ifndef LAB2_CUBE_INIT_HALFEDGEMESH_H
#define LAB2_CUBE_INIT_HALFEDGEMESH_H

#include "glm/glm.hpp"

struct HalfEdge;

struct Vertex
{
    glm::vec3* pt;
    HalfEdge* he;
    int id;
};

struct Edge
{
    HalfEdge* he;
};

struct Face
{
    HalfEdge* he;
};

struct HalfEdge
{
    HalfEdge* twin;
    HalfEdge* next;
    Vertex* vertex;
    Edge* edge;
    Face* face;
};

#endif //LAB2_CUBE_INIT_HALFEDGEMESH_H