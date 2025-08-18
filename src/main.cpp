#include <cstdio>
#include <cmath>
#include <vector>
#include <unordered_set>

#include <../stb_image.h>

#include <include/glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "gfx/shader.h"
#include "gfx/renderer.h"
#include "world/world.h"
#include "util/frustum.h"
#include "util/timer.h"

static void glfwError(int code, const char* desc){ std::fprintf(stderr, "GLFW error %d: %s\n", code, desc); }

struct Camera {
  glm::vec3 pos{0.0f, 40.0f, 80.0f};
  float yaw = -90.0f; // degrees, -Z forward
  float pitch = -15.0f;
  float fov = 70.0f;
};

int main(){
  glfwSetErrorCallback(glfwError);
  if(!glfwInit()){ std::fprintf(stderr, "Failed to init GLFW\n"); return 1; }
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow* win = glfwCreateWindow(1280, 720, "Voxel Engine", nullptr, nullptr);
  if(!win){ std::fprintf(stderr, "Failed to create window\n"); glfwTerminate(); return 1; }
  glfwMakeContextCurrent(win);
  glfwSwapInterval(1);

  if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
    std::fprintf(stderr, "Failed to load GL\n");
    return 1;
  }

  std::printf("OpenGL %s\n", glGetString(GL_VERSION));

  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  glFrontFace(GL_CCW);

  // Shader
  Shader sh;
  std::string err;
  if(!sh.loadFromFiles("shaders/voxel.vert", "shaders/voxel.frag", &err)){
    std::fprintf(stderr, "%s\n", err.c_str());
    return 1;
  }


  // Procedural atlas
  unsigned atlasTex = loadTexture2D("b:/scranvox/assets/textures/atlas.png");
  if (!atlasTex) { std::fprintf(stderr, "Failed to load atlas.png\n"); return 1; }

  // World
  World world;

  // Pre-create a ring of chunks around origin in XZ, y=[0..1]
  const int R = 6;
  for(int cz=-R; cz<=R; ++cz){
    for(int cx=-R; cx<=R; ++cx){
      for(int cy=0; cy<=1; ++cy){
        Chunk* c = world.getOrCreate({cx,cy,cz});
        world.meshChunk(*c);
      }
    }
  }

  // Basic camera controls
  Camera cam{};
  double lastX=640, lastY=360; bool firstMouse=true; bool mouseCaptured=false;
  glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

  auto getView = [&](){
    glm::vec3 fwd{
      cos(glm::radians(cam.yaw))*cos(glm::radians(cam.pitch)),
      sin(glm::radians(cam.pitch)),
      sin(glm::radians(cam.yaw))*cos(glm::radians(cam.pitch))
    };
    return glm::lookAt(cam.pos, cam.pos + glm::normalize(fwd), glm::vec3(0,1,0));
  };

  Timer frameTimer; double dt=0.016;

  while(!glfwWindowShouldClose(win)){
    double t0 = frameTimer.elapsed();
    glfwPollEvents();

    int w,h; glfwGetFramebufferSize(win, &w, &h);
    float aspect = (h>0? float(w)/float(h) : 1.0f);

    // Input
    const float speed = 30.0f * (float)dt;
    glm::vec3 fwd{
      cos(glm::radians(cam.yaw))*cos(glm::radians(cam.pitch)),
      0.0f,
      sin(glm::radians(cam.yaw))*cos(glm::radians(cam.pitch))
    };
    fwd = glm::normalize(fwd);
    glm::vec3 right = glm::normalize(glm::cross(fwd, glm::vec3(0,1,0)));

    if(glfwGetKey(win, GLFW_KEY_W)==GLFW_PRESS) cam.pos += fwd*speed;
    if(glfwGetKey(win, GLFW_KEY_S)==GLFW_PRESS) cam.pos -= fwd*speed;
    if(glfwGetKey(win, GLFW_KEY_A)==GLFW_PRESS) cam.pos -= right*speed;
    if(glfwGetKey(win, GLFW_KEY_D)==GLFW_PRESS) cam.pos += right*speed;
    if(glfwGetKey(win, GLFW_KEY_SPACE)==GLFW_PRESS) cam.pos.y += speed;
    if(glfwGetKey(win, GLFW_KEY_LEFT_SHIFT)==GLFW_PRESS) cam.pos.y -= speed;

    if(glfwGetMouseButton(win, GLFW_MOUSE_BUTTON_RIGHT)==GLFW_PRESS){
      if(!mouseCaptured){
        mouseCaptured=true; glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        double cx,cy; glfwGetCursorPos(win,&cx,&cy); lastX=cx; lastY=cy; firstMouse=false;
      }
      double x,y; glfwGetCursorPos(win, &x, &y);
      float dx = float(x - lastX); float dy = float(lastY - y);
      lastX = x; lastY = y;
      const float sens = 0.08f;
      cam.yaw += dx*sens; cam.pitch += dy*sens;
      cam.pitch = glm::clamp(cam.pitch, -89.0f, 89.0f);
    } else if(mouseCaptured){
      mouseCaptured=false; glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }

    glm::mat4 P = glm::perspective(glm::radians(cam.fov), aspect, 0.1f, 1000.0f);
    glm::mat4 V = getView();
    glm::mat4 VP = P*V;
    Frustum fr = extractFrustum(VP);

    glViewport(0,0,w,h);
    glClearColor(0.52f,0.76f,0.95f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    sh.use();
    sh.setInt("uAtlas", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, atlasTex);

    // Draw visible chunks
    int drawn=0; int total=0;
    for(auto& kv : world.chunks){
      Chunk& c = kv.second; ++total;
      world.meshChunk(c); // no-op if not dirty
      glm::vec3 mn = c.worldMin();
      glm::vec3 mx = c.worldMax();
      if(!aabbInFrustum(fr, mn, mx)) continue;

      glm::mat4 M(1.0f); // chunks are already in world space via vertex positions
      glm::mat4 MVP = VP * M;
      sh.setMat4("uMVP", MVP);
      drawMesh(c.gpu);
      ++drawn;
    }

    // Title with stats
    static char title[256];
    std::snprintf(title, sizeof(title), "Voxel Engine - chunks: %d, drawn: %d, cam:(%.1f,%.1f,%.1f)",
      (int)world.chunks.size(), drawn, cam.pos.x, cam.pos.y, cam.pos.z);
    glfwSetWindowTitle(win, title);

    glfwSwapBuffers(win);

    dt = frameTimer.elapsed() - t0;
  }

  glfwTerminate();
  return 0;
}