#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"
#include <GL/gl.h>
#include <algorithm>
#include <iostream>
#include "mesh.h"

// -----------------------------------------------------------------------------
// OBJ 로드
// -----------------------------------------------------------------------------
bool CMesh::LoadOBJ(const std::string& path)
{

    tinyobj::attrib_t                attrib;
    std::vector<tinyobj::shape_t>    shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;

    bool ok = tinyobj::LoadObj(&attrib, &shapes, &materials,
        &warn, &err, path.c_str());
    if (!warn.empty()) std::cout << "[WARN] " << warn;
    if (!err.empty())  std::cerr << "[ERR ] " << err;
    if (!ok) return false;

    // 정점 위치 풀
    const size_t nV = attrib.vertices.size() / 3;
    _positions.resize(nV);
    for (size_t i = 0; i < nV; ++i) {
        _positions[i] = { attrib.vertices[3 * i + 0],
                           attrib.vertices[3 * i + 1],
                           attrib.vertices[3 * i + 2] };
    }

    // 정점 법선 풀
    const size_t nN = attrib.normals.size() / 3;
    _normals.resize(nN);
    for (size_t i = 0; i < nN; ++i) {
        _normals[i] = { attrib.normals[3 * i + 0],
                         attrib.normals[3 * i + 1],
                         attrib.normals[3 * i + 2] };
    }

    // 면을 삼각형으로 모음 (n-gon은 fan 삼각화). 위치/법선 인덱스를 짝지어 저장.
    _triPosIdx.clear();
    _triNrmIdx.clear();
    for (const auto& s : shapes) {
        const auto& mesh = s.mesh;
        size_t off = 0;
        for (size_t f = 0; f < mesh.num_face_vertices.size(); ++f) {
            int fv = mesh.num_face_vertices[f];
            for (int k = 1; k + 1 < fv; ++k) {
                const tinyobj::index_t& i0 = mesh.indices[off + 0];
                const tinyobj::index_t& i1 = mesh.indices[off + k];
                const tinyobj::index_t& i2 = mesh.indices[off + k + 1];

                _triPosIdx.push_back(i0.vertex_index);
                _triPosIdx.push_back(i1.vertex_index);
                _triPosIdx.push_back(i2.vertex_index);

                // normal_index는 없으면 -1
                _triNrmIdx.push_back(i0.normal_index);
                _triNrmIdx.push_back(i1.normal_index);
                _triNrmIdx.push_back(i2.normal_index);
            }
            off += fv;
        }
    }

    // AABB → 중심/스케일
    if (!_positions.empty()) {
        Vec3 mn = _positions[0], mx = _positions[0];
        for (const auto& p : _positions) {
            mn.x = std::min(mn.x, p.x); mn.y = std::min(mn.y, p.y); mn.z = std::min(mn.z, p.z);
            mx.x = std::max(mx.x, p.x); mx.y = std::max(mx.y, p.y); mx.z = std::max(mx.z, p.z);
        }
        _center = { 0.5f * (mn.x + mx.x), 0.5f * (mn.y + mx.y), 0.5f * (mn.z + mx.z) };
        float ex = 0.5f * (mx.x - mn.x);
        float ey = 0.5f * (mx.y - mn.y);
        float ez = 0.5f * (mx.z - mn.z);
        float r = std::sqrt(ex * ex + ey * ey + ez * ez);
        _scale = (r > 1e-20f) ? (1.0f / r) : 1.0f;
    }

    std::cout << "loaded: " << path
        << "  verts=" << _positions.size()
        << "  normals=" << _normals.size()
        << "  tris=" << _triPosIdx.size() / 3 << "\n";
    return true;
}

void CMesh::DrawMesh()
{
    const bool hasNormals = !_normals.empty();
    glBegin(GL_TRIANGLES);
    for (size_t t = 0; t < _triPosIdx.size(); t += 3) {
        const Vec3& p0 = _positions[_triPosIdx[t + 0]];
        const Vec3& p1 = _positions[_triPosIdx[t + 1]];
        const Vec3& p2 = _positions[_triPosIdx[t + 2]];

        if (hasNormals &&
            _triNrmIdx[t + 0] >= 0 &&
            _triNrmIdx[t + 1] >= 0 &&
            _triNrmIdx[t + 2] >= 0)
        {
            // 정점별 법선 (smooth shading)
            const Vec3& n0 = _normals[_triNrmIdx[t + 0]];
            const Vec3& n1 = _normals[_triNrmIdx[t + 1]];
            const Vec3& n2 = _normals[_triNrmIdx[t + 2]];

            glNormal3f(n0.x, n0.y, n0.z); glVertex3f(p0.x, p0.y, p0.z);
            glNormal3f(n1.x, n1.y, n1.z); glVertex3f(p1.x, p1.y, p1.z);
            glNormal3f(n2.x, n2.y, n2.z); glVertex3f(p2.x, p2.y, p2.z);
        }
        else {
            // 폴백: 면법선 (flat shading)
            Vec3 n = normalize(cross(sub(p1, p0), sub(p2, p0)));
            glNormal3f(n.x, n.y, n.z);
            glVertex3f(p0.x, p0.y, p0.z);
            glVertex3f(p1.x, p1.y, p1.z);
            glVertex3f(p2.x, p2.y, p2.z);
        }
    }
    glEnd();
}