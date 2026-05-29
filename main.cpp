#include <windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <cmath>
#include <mmsystem.h>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLu32.lib")

#pragma comment(lib, "winmm.lib")

HDC hDC = NULL;
HGLRC hRC = NULL;

float playerX = 0.0f;
float playerY = 0.5f;
float playerZ = 3.0f;
float playerAngle = 0.0f;

float moveSpeed = 4.0f;
float turnSpeed = 2.5f;

int windowWidth = 800;
int windowHeight = 600;

float doorX = 0.0f;
float doorZ = 0.0f;
float doorWidth = 0.8f;
float doorAngle = 0.0f;
bool isDoorOpening = false;

float keyX = -2.8f;  
float keyY = 0.6f;    
float keyZ = 2.0f;   
bool hasKey = false;  

float worldMinX = -3.0f;
float worldMaxX = 3.0f;
float worldMinZ = -6.0f;
float worldMaxZ = 6.0f;

LONGLONG lastTime = 0;
LONGLONG timerFrequency = 0;
float deltaTime = 0.0f;

void CheckCollision(float oldX, float oldZ) {
    float r = 0.2f;

    if (playerX < worldMinX + r) playerX = oldX;
    if (playerX > worldMaxX - r) playerX = oldX;
    if (playerZ < worldMinZ + r) playerZ = oldZ;
    if (playerZ > worldMaxZ - r) playerZ = oldZ;

    if ((oldZ >= r && playerZ < r) || (oldZ <= -r && playerZ > -r)) {
        bool inDoorway = (playerX >= doorX + r) && (playerX <= (doorX + doorWidth) - r);
        if (inDoorway) {
            if (doorAngle < 45.0f) playerZ = oldZ;
        }
        else {
            playerZ = oldZ;
        }
    }

    if (playerZ >= -r && playerZ <= r) {
        if (playerX < doorX + r || playerX >(doorX + doorWidth) - r) {
            playerX = oldX;
        }
    }
}

void UpdateGameLogic() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    LONGLONG currentTime = li.QuadPart;

    deltaTime = (float)(currentTime - lastTime) / timerFrequency;
    lastTime = currentTime;

    if (deltaTime > 0.1f) deltaTime = 0.1f;

    float doorSpeed = 200.0f * deltaTime;
    if (isDoorOpening) {
        if (doorAngle < 90.0f) doorAngle += doorSpeed;
        if (doorAngle > 90.0f) doorAngle = 90.0f;
    }
    else {
        if (doorAngle > 0.0f) doorAngle -= doorSpeed;
        if (doorAngle < 0.0f) doorAngle = 0.0f;
    }
}

void DrawDoor() {
    glPushMatrix();
    glTranslatef(doorX, 0.0f, doorZ);
    glRotatef(doorAngle, 0.0f, 1.0f, 0.0f);

    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.25f, 0.05f);
    glVertex3f(0.0f, 0.0f, 0.02f);
    glVertex3f(doorWidth, 0.0f, 0.02f);
    glVertex3f(doorWidth, 1.2f, 0.02f);
    glVertex3f(0.0f, 1.2f, 0.02f);

    glVertex3f(0.0f, 0.0f, -0.02f);
    glVertex3f(doorWidth, 0.0f, -0.02f);
    glVertex3f(doorWidth, 1.2f, -0.02f);
    glVertex3f(0.0f, 1.2f, -0.02f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.84f, 0.0f);
    float hx = doorWidth - 0.1f;
    glVertex3f(hx, 0.5f, 0.04f);
    glVertex3f(hx + 0.05f, 0.5f, 0.04f);
    glVertex3f(hx + 0.05f, 0.55f, 0.04f);
    glVertex3f(hx, 0.55f, 0.04f);
    glEnd();

    glPopMatrix();
}

void DrawGridFloor() {
    glBegin(GL_QUADS);
    for (int x = -4; x < 4; x++) {
        for (int z = -7; z < 7; z++) {
            if (x >= worldMinX && x < worldMaxX && z >= worldMinZ && z < worldMaxZ) {
                if ((x + z) % 2 == 0) glColor3f(0.3f, 0.3f, 0.35f);
                else glColor3f(0.2f, 0.2f, 0.25f);

                glVertex3f((float)x, 0.0f, (float)z);
                glVertex3f((float)x + 1, 0.0f, (float)z);
                glVertex3f((float)x + 1, 0.0f, (float)z + 1);
                glVertex3f((float)x, 0.0f, (float)z + 1);
            }
        }
    }
    glEnd();
}

void DrawWalls() {
    float h = 2.0f; 
    glBegin(GL_QUADS);

    glColor3f(0.4f, 0.45f, 0.5f);

    glVertex3f(worldMinX, 0.0f, worldMinZ);
    glVertex3f(worldMaxX, 0.0f, worldMinZ);
    glVertex3f(worldMaxX, h, worldMinZ);
    glVertex3f(worldMinX, h, worldMinZ);

    glVertex3f(worldMinX, 0.0f, worldMaxZ);
    glVertex3f(worldMaxX, 0.0f, worldMaxZ);
    glVertex3f(worldMaxX, h, worldMaxZ);
    glVertex3f(worldMinX, h, worldMaxZ);

    glVertex3f(worldMinX, 0.0f, worldMinZ);
    glVertex3f(worldMinX, 0.0f, worldMaxZ);
    glVertex3f(worldMinX, h, worldMaxZ);
    glVertex3f(worldMinX, h, worldMinZ);

    glVertex3f(worldMaxX, 0.0f, worldMinZ);
    glVertex3f(worldMaxX, 0.0f, worldMaxZ);
    glVertex3f(worldMaxX, h, worldMaxZ);
    glVertex3f(worldMaxX, h, worldMinZ);

    glColor3f(0.5f, 0.55f, 0.6f); 

    glVertex3f(worldMinX, 0.0f, 0.0f);
    glVertex3f(doorX, 0.0f, 0.0f);
    glVertex3f(doorX, h, 0.0f);
    glVertex3f(worldMinX, h, 0.0f);

    glVertex3f(doorX + doorWidth, 0.0f, 0.0f);
    glVertex3f(worldMaxX, 0.0f, 0.0f);
    glVertex3f(worldMaxX, h, 0.0f);
    glVertex3f(doorX + doorWidth, h, 0.0f);

    glVertex3f(doorX, 1.2f, 0.0f);
    glVertex3f(doorX + doorWidth, 1.2f, 0.0f);
    glVertex3f(doorX + doorWidth, h, 0.0f);
    glVertex3f(doorX, h, 0.0f);

    glEnd();
}
void ProcessInput() {
    float oldX = playerX;
    float oldZ = playerZ;

    float currentMoveSpeed = moveSpeed * deltaTime;
    float currentTurnSpeed = turnSpeed * deltaTime;

  

    if (GetAsyncKeyState('W') & 0x8000) {
        playerX += sin(playerAngle) * currentMoveSpeed;
        playerZ -= cos(playerAngle) * currentMoveSpeed;
    }
    if (GetAsyncKeyState('S') & 0x8000) {
        playerX -= sin(playerAngle) * currentMoveSpeed;
        playerZ += cos(playerAngle) * currentMoveSpeed;
    }
    if (GetAsyncKeyState('A') & 0x8000) {
        playerAngle -= currentTurnSpeed;
    }
    if (GetAsyncKeyState('D') & 0x8000) {
        playerAngle += currentTurnSpeed;
    }

    if (playerX != oldX || playerZ != oldZ) {
        CheckCollision(oldX, oldZ);
    }
}

void DrawInventoryHUD() {
    if (hasKey) {
        glMatrixMode(GL_PROJECTION);
        glPushMatrix(); 
        glLoadIdentity();

        glOrtho(0, windowWidth, 0, windowHeight, -1, 1);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        glDisable(GL_DEPTH_TEST);

        float slotX = (float)windowWidth - 80.0f;
        float slotY = 30.0f;
        float slotSize = 50.0f;

        glBegin(GL_QUADS);

        glColor3f(0.15f, 0.15f, 0.15f);
        glVertex2f(slotX, slotY);
        glVertex2f(slotX + slotSize, slotY);
        glVertex2f(slotX + slotSize, slotY + slotSize);
        glVertex2f(slotX, slotY + slotSize);

        glColor3f(0.6f, 0.6f, 0.6f);
        glVertex2f(slotX + 2, slotY + 2);
        glVertex2f(slotX + slotSize - 2, slotY + 2);
        glVertex2f(slotX + slotSize - 2, slotY + slotSize - 2);
        glVertex2f(slotX + 2, slotY + slotSize - 2);

        glColor3f(1.0f, 0.85f, 0.0f);
        glVertex2f(slotX + 15, slotY + 20);
        glVertex2f(slotX + 35, slotY + 20);
        glVertex2f(slotX + 35, slotY + 30);
        glVertex2f(slotX + 15, slotY + 30);
        glEnd();

        glEnable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
    }
}

void DrawKeyOnWall() {
    if (!hasKey) {
        glPushMatrix();

        glTranslatef(keyX, keyY, keyZ);

        glBegin(GL_QUADS);
        glColor3f(1.0f, 0.85f, 0.0f); 

        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(0.05f, 0.0f, 0.25f);
        glVertex3f(0.05f, 0.1f, 0.25f);
        glVertex3f(0.0f, 0.1f, 0.0f);

        glVertex3f(0.01f, 0.0f, 0.0f);
        glVertex3f(0.06f, 0.0f, 0.25f);
        glVertex3f(0.06f, 0.1f, 0.25f);
        glVertex3f(0.01f, 0.1f, 0.0f);
        glEnd();

        glPopMatrix();
    }
}

void SetupPixelFormat(HDC hdc) {
    PIXELFORMATDESCRIPTOR pfd = {
        sizeof(PIXELFORMATDESCRIPTOR), 1,
        PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
        PFD_TYPE_RGBA, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        24, 8, 0, 0, 0, 0, 0, 0
    };
    int pixelFormat = ChoosePixelFormat(hdc, &pfd);
    SetPixelFormat(hdc, pixelFormat, &pfd);
}

void InitOpenGL(HWND hwnd) {
    hDC = GetDC(hwnd);
    SetupPixelFormat(hDC);
    hRC = wglCreateContext(hDC);
    wglMakeCurrent(hDC, hRC);

    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    LARGE_INTEGER li;
    QueryPerformanceFrequency(&li);
    timerFrequency = li.QuadPart;
    QueryPerformanceCounter(&li);
    lastTime = li.QuadPart;
}

void CloseOpenGL(HWND hwnd) {
    wglMakeCurrent(NULL, NULL);
    if (hRC) wglDeleteContext(hRC);
    if (hDC) ReleaseDC(hwnd, hDC);
}

void SetupProjection() {
    glViewport(0, 0, windowWidth, windowHeight);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)windowWidth / (double)windowHeight, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void Render() {
    UpdateGameLogic();
    ProcessInput();

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float lookX = playerX + sin(playerAngle);
    float lookZ = playerZ - cos(playerAngle);

    gluLookAt(playerX, playerY, playerZ,
        lookX, playerY, lookZ,
        0.0f, 1.0f, 0.0f);

    DrawGridFloor();
    DrawWalls();
    DrawKeyOnWall();
    DrawDoor();
    DrawInventoryHUD();
    SwapBuffers(hDC);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_SIZE:
        windowWidth = LOWORD(lParam);
        windowHeight = HIWORD(lParam);
        SetupProjection();
        return 0;

    case WM_KEYDOWN:
        if (wParam == 'E') {
            if (!hasKey) {
                float distToKey = sqrt((playerX - keyX) * (playerX - keyX) + (playerZ - keyZ) * (playerZ - keyZ));
                if (distToKey < 1.2f) {
                    hasKey = true;
                    return 0;
                }
            }
            float distToDoor = sqrt((playerX - (doorX + doorWidth / 2)) * (playerX - (doorX + doorWidth / 2)) + (playerZ - doorZ) * (playerZ - doorZ));
            if (distToDoor < 1.5f) {
                if (hasKey) {
                    isDoorOpening = !isDoorOpening;
                    PlaySoundA("SystemAsterisk", NULL, SND_ALIAS | SND_ASYNC);
                }
            }
        }
        if (wParam == VK_ESCAPE) {
            DestroyWindow(hwnd);
        }
        return 0;

    case WM_DESTROY:
        CloseOpenGL(hwnd);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"Game";
    WNDCLASS wc = { };
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.style = CS_OWNDC;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, L"Door",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);

    InitOpenGL(hwnd);
    SetupProjection();

    MSG msg = { };
    while (msg.message != WM_QUIT) {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else {
            Render();
        }
    }
    return 0;
}
