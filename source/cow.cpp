#include "cow.h"
#include "HalfEdgeMesh.h"
#include <map>
#include <iostream>

MeshCow::MeshCow()
{
    setup();
}

void MeshCow::setup()
{
    glCreateVertexArrays(1, &vaoHandle);
    glCreateBuffers(1, &vbo_cow_vertices);
    glCreateBuffers(1, &vbo_cow_normals);
    glCreateBuffers(1, &ibo_cow_elements);

    calculateNormal();
    calculateHalfEdge();
    //setBoundaryEdgeColor();
    applySmoothingStep(10);
    glNamedBufferData(vbo_cow_vertices, sizeof(glm::vec3)*1732, vertices, GL_STATIC_DRAW);
    glNamedBufferData(vbo_cow_normals, sizeof(glm::vec3)*1732, normals.data(), GL_STATIC_DRAW);
    glNamedBufferData(ibo_cow_elements, sizeof(nvertices), nvertices, GL_STATIC_DRAW);

    glVertexArrayVertexBuffer(vaoHandle, 0, vbo_cow_vertices, 0, sizeof(glm::vec3));
    glVertexArrayVertexBuffer(vaoHandle, 1, vbo_cow_normals, 0, sizeof(glm::vec3));

    glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 0, 0);
    glEnableVertexArrayAttrib(vaoHandle, 0);
    glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 1, 1);
    glEnableVertexArrayAttrib(vaoHandle, 1);
    glVertexArrayElementBuffer(vaoHandle, ibo_cow_elements);

}

void MeshCow::calculateNormal()
{
    const uint32_t ntris = 3156;
    normals.resize(1732, glm::vec3(0.0f)); //std::vector 사용 한 경우 , 배열 사용 한 경우 필요 x
    for (uint32_t i = 0; i < ntris; ++i)
    {
        const glm::vec3 & v0 = vertices[nvertices[i * 3]]; //v0
        const glm::vec3 & v1 = vertices[nvertices[i * 3 + 1]]; //v1
        const glm::vec3 & v2 = vertices[nvertices[i * 3 + 2]]; //v2

        glm::vec3 n = glm::normalize(glm::cross(v1 - v0, v2 - v0));

        normals[nvertices[i * 3]] += n;
        normals[nvertices[i * 3+1]] += n;
        normals[nvertices[i * 3+2]] += n;
    }
    for (auto& n : normals)
    {
        n = glm::normalize(n);
    }
}

void MeshCow::calculateHalfEdge()
{
    std::map<std::pair<int,int>, std::vector<HalfEdge*>> edges;

    he_vertices.reserve(1732);
    he_vertices.resize(1732);

    for (int i = 0; i < 1732; i++)
    {
        he_vertices[i].pt = &vertices[i];
        he_vertices[i].he = nullptr;
        he_vertices[i].id = i;
    }

    for (uint32_t i = 0; i < 9468; i += 3)
    {
        int v0 = nvertices[i];
        int v1 = nvertices[i+1];
        int v2 = nvertices[i+2];

        int verts[3] = {v0,v1,v2};
        HalfEdge* hes[3];

        for (int j = 0; j < 3; j++)
        {
            int start = verts[j];
            int end = verts[(j+1)%3];

            HalfEdge* edge = new HalfEdge();
            edge->vertex = &he_vertices[start];

            if (he_vertices[start].he == nullptr)
                he_vertices[start].he = edge;

            half_edges.push_back(edge);
            hes[j] = edge;

            auto key = std::make_pair(std::min(start,end), std::max(start,end));
            edges[key].push_back(edge);
        }

        for (int j = 0; j < 3; j++)
            hes[j]->next = hes[(j+1)%3];
    }

    // twin linking
    for (auto& [key, hes] : edges)
    {
        if (hes.size() == 2)
        {
            hes[0]->twin = hes[1];
            hes[1]->twin = hes[0];
        }
    }
}

void MeshCow::setBoundaryEdgeColor()
{
    for (auto he : half_edges)
    {
        if (he->twin == nullptr)
        {
            int v_start = he->vertex->id;
            int v_end = he->next->vertex->id;
            normals[v_start] = glm::vec3(0.0f, 0.0f, 0.0f);
            normals[v_end] = glm::vec3(0.0f, 0.0f, 0.0f);
        }
    }
}

std::vector<Vertex*> MeshCow::findNeighbors(Vertex* v)
{
    std::vector<Vertex*> neighbors;

    if (!v || !v->he) return neighbors;

    HalfEdge* start = v->he;
    HalfEdge* he = start;

    do
    {
        if (he->twin && he->twin->vertex)
        {
            neighbors.push_back(he->twin->vertex);
            he = he->twin->next;
            //std::cout << "Vertex " << v->id << " neighbors: " << neighbors.size() << std::endl;
        }
        if (!he->twin)
        {
            //std::cout << "Boundary at vertex " << v->id << std::endl;
            break;
        }
    } while (he != start);

    return neighbors;
}

void MeshCow::applySmoothing(float lambda)
{
    std::vector<glm::vec3> newVertices(he_vertices.size());

    for (auto& v : he_vertices)
    {
        newVertices[v.id] = *v.pt;
        if (isBoundary(&v))
            continue;
        glm::vec3 sum(0.0f);
        auto neighbors = findNeighbors(&v);
        for (auto n : neighbors)
        {
            sum += *n->pt;
        }
        if (neighbors.size() == 0)
            continue;
        glm::vec3 avg = sum / (float)neighbors.size();
        newVertices[v.id] = *v.pt + lambda * (avg - *v.pt);
    }

    for (int i = 0; i < newVertices.size(); i++)
    {
        vertices[i] = newVertices[i];
    }
}

void MeshCow::applySmoothingStep(int steps)
{
    for (int i = 0; i < steps; i++)
    {
        applySmoothing(0.1f);
    }
}

bool MeshCow::isBoundary(Vertex* v)
{
    HalfEdge* start = v->he;
    HalfEdge* he = start;

    do
    {
        if (he->twin == nullptr)
        {
            return true;
        }
        he = he->twin->next;
    } while (he != start);
    return false;
}

void MeshCow::draw()
{
    glBindVertexArray(vaoHandle);
    int size;
    glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
    float elementsCount = size / sizeof(GLuint);
    glDrawElements(GL_TRIANGLES, elementsCount, GL_UNSIGNED_INT, 0);
}
       