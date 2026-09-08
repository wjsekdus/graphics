#include <vector>
#include <string>
#include <cmath>

// -----------------------------------------------------------------------------
// 전역 상태
// -----------------------------------------------------------------------------
struct Vec3 { float x, y, z; };
// -----------------------------------------------------------------------------
// 작은 벡터 유틸
// -----------------------------------------------------------------------------
static Vec3 sub(const Vec3& a, const Vec3& b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
static Vec3 cross(const Vec3& a, const Vec3& b) {
    return { a.y * b.z - a.z * b.y,
             a.z * b.x - a.x * b.z,
             a.x * b.y - a.y * b.x };
}
static Vec3 normalize(const Vec3& v) {
    float L = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (L < 1e-20f) return { 0,0,1 };
    return { v.x / L, v.y / L, v.z / L };
}

class CMesh {
public:
    std::vector<Vec3>         _positions;  // 정점 좌표 풀
    std::vector<Vec3>         _normals;    // 법선 풀 (파일의 vn)
    std::vector<unsigned int> _triPosIdx; // 삼각형 위치 인덱스
    std::vector<unsigned int> _triNrmIdx; // 삼각형 법선 인덱스 (동일 길이)

    // 모델 정규화 정보 (AABB 중심을 원점으로, 반지름 1로 스케일)
    Vec3  _center = { 0,0,0 };
    float _scale = 1.0f;
    bool LoadOBJ(const std::string& path);
    void DrawMesh();
};



// 카메라/입력 상태
//float g_yaw = 25.0f;   // Y축 회전 (도)
//float g_pitch = 15.0f;   // X축 회전 (도)
//float g_dist = 3.0f;    // 카메라 거리
//
//int  g_lastX = 0, g_lastY = 0;
//bool g_dragging = false;
//glColor3f(1.0, 0.3, 0.3);


