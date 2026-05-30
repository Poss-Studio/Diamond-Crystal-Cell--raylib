#include <raylib.h>
#include <math.h>
#define ATOMS_COUNT 8
#define SCALE 3.0f          // 晶胞放大倍数
#define BOND_THRESHOLD 0.45f // 最近邻距离阈值（相对于 SCALE 归一化）
int main(int argc,char *argv[])
{
    // 初始化窗口
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Diamond Crystal Cell - Raylib");
    // 定义相机（轨道模式，自动绕 Y 轴旋转）
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 5.0f, 5.0f, 5.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    // 金刚石晶胞原子位置（归一化坐标 0~1）
    // 第一套面心立方位置
    Vector3 atoms[ATOMS_COUNT] = {
        {0.0f, 0.0f, 0.0f},
        {0.0f, 0.5f, 0.5f},
        {0.5f, 0.0f, 0.5f},
        {0.5f, 0.5f, 0.0f},
        // 第二套偏移 (1/4,1/4,1/4)
        {0.25f, 0.25f, 0.25f},
        {0.25f, 0.75f, 0.75f},
        {0.75f, 0.25f, 0.75f},
        {0.75f, 0.75f, 0.25f}
    };
    // 缩放并居中（使晶胞中心位于原点）
    for (int i = 0; i < ATOMS_COUNT; i++)
    {
        atoms[i].x = (atoms[i].x - 0.5f) * SCALE;
        atoms[i].y = (atoms[i].y - 0.5f) * SCALE;
        atoms[i].z = (atoms[i].z - 0.5f) * SCALE;
    }
    // 预计算最近邻距离（归一化距离 * SCALE）
    float bondDistance = sqrt(3.0f) / 4.0f * SCALE; // 最近邻理论距离 ≈ 0.433*SCALE
    float threshold = bondDistance * 1.1f; // 允许的误差
    SetTargetFPS(60);
    // 主循环
    while (!WindowShouldClose())
    {
        // 更新相机（轨道旋转）
        UpdateCamera(&camera, CAMERA_ORBITAL);
        BeginDrawing();
		//清空背景内渲染
            ClearBackground(BLACK);
            BeginMode3D(camera);
                // 绘制晶胞线框（立方体）
                DrawCubeWires((Vector3){0,0,0}, SCALE, SCALE, SCALE, WHITE);

                // 绘制原子球（用不同颜色区分两套）
                for (int i = 0; i < ATOMS_COUNT; i++)
                {			
                    Color color = (i < 4) ? RED : BLUE; // 第一套红，第二套蓝
                    DrawSphere(atoms[i], 0.15f * SCALE, color);
                }
                // 绘制最近邻键（遍历所有原子对）
                for (int i = 0; i < ATOMS_COUNT; i++)
                {
                    for (int j = i + 1; j < ATOMS_COUNT; j++)
                    {
                        Vector3 a = atoms[i];
                        Vector3 b = atoms[j];
                        float dx = a.x - b.x;
                        float dy = a.y - b.y;
                        float dz = a.z - b.z;
                        float dist = sqrt(dx*dx + dy*dy + dz*dz);
                        if (fabs(dist - bondDistance) < threshold)
                        {
                            DrawLine3D(a, b, GRAY);
                        }
                    }
                }
            EndMode3D();
            // 屏幕文字
            DrawFPS(10, 10);
            DrawText("Diamond Crystal Cell (rotating)", 10, 40, 20, GREEN);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
