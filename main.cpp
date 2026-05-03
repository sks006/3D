#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "camera.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>
#include <vector>

using namespace std;

// ─── Window ───────────────────────────────────────────────────────────────────
const unsigned int SCR_WIDTH = 1000;
const unsigned int SCR_HEIGHT = 750;

// ─── Camera ───────────────────────────────────────────────────────────────────
Camera camera(glm::vec3(0.0f, 0.5f, 4.5f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// ─── Portrait mesh ────────────────────────────────────────────────────────────
unsigned int portraitVAO, portraitVBO, portraitEBO;
int portraitIndexCount = 0;

// ─── Room mesh ────────────────────────────────────────────────────────────────
unsigned int roomVAO, roomVBO;
int roomVertexCount = 0;

// ─── Frame mesh ───────────────────────────────────────────────────────────────
unsigned int frameVAO, frameVBO;
int frameVertexCount = 0;

// ─── Callbacks ────────────────────────────────────────────────────────────────
void framebuffer_size_callback(GLFWwindow *window, int w, int h) { glViewport(0, 0, w, h); }
void scroll_callback(GLFWwindow *, double, double yoff) { camera.ProcessMouseScroll((float)yoff); }

void mouse_callback(GLFWwindow *, double xposIn, double yposIn)
{
    float xpos = (float)xposIn, ypos = (float)yposIn;
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    camera.ProcessMouseMovement(xpos - lastX, lastY - ypos);
    lastX = xpos;
    lastY = ypos;
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        camera.ProcessKeyboard(UPWARD, deltaTime); // optional
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        camera.ProcessKeyboard(DOWNWARD, deltaTime); // optional
}

// ─────────────────────────────────────────────────────────────────────────────
//  Build portrait mesh from image pixels (brightness → colour thresholded)
// ─────────────────────────────────────────────────────────────────────────────
void setupPortraitModel(const char *imagePath)
{
    int width, height, channels;
    unsigned char *data = stbi_load(imagePath, &width, &height, &channels, 0);
    if (!data)
    {
        cout << "Failed to load image: " << imagePath << endl;
        return;
    }

    float aspect = (float)width / (float)height;

    // Portrait is 1.4 units tall, centered, placed against the back wall
    float portW = 1.4f * aspect;
    float portH = 1.4f;

    vector<float> vertices; // x y z  r g b
    vector<unsigned int> indices;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            float px = ((float)x / (width - 1) - 0.5f) * portW;
            float py = (1.0f - (float)y / (height - 1) - 0.5f) * portH;

            int idx = (y * width + x) * channels;
            float r = data[idx] / 255.0f;
            float g = (channels >= 3) ? data[idx + 1] / 255.0f : r;
            float b = (channels >= 3) ? data[idx + 2] / 255.0f : r;

            float brightness = 0.2126f * r + 0.7152f * g + 0.0722f * b;

            // Threshold colouring matching fragmentShader.fs
            float cr, cg, cb;
            if (brightness < 0.3f)
            {
                cr = 0.05f;
                cg = 0.03f;
                cb = 0.05f;
            } // deep shadow
            else if (brightness < 0.7f)
            {
                cr = r;
                cg = g;
                cb = b;
            } // true colour mid-tone
            else
            {
                cr = 1.0f;
                cg = 0.97f;
                cb = 0.88f;
            } // warm highlight

            vertices.push_back(px);
            vertices.push_back(py);
            vertices.push_back(0.0f);
            vertices.push_back(cr);
            vertices.push_back(cg);
            vertices.push_back(cb);
        }
    }

    for (int y = 0; y < height - 1; y++)
    {
        for (int x = 0; x < width - 1; x++)
        {
            unsigned int i0 = y * width + x;
            unsigned int i1 = i0 + 1;
            unsigned int i2 = (y + 1) * width + x;
            unsigned int i3 = i2 + 1;
            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i1);
            indices.push_back(i1);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }
    portraitIndexCount = (int)indices.size();

    glGenVertexArrays(1, &portraitVAO);
    glGenBuffers(1, &portraitVBO);
    glGenBuffers(1, &portraitEBO);

    glBindVertexArray(portraitVAO);
    glBindBuffer(GL_ARRAY_BUFFER, portraitVBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, portraitEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    stbi_image_free(data);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Build room geometry  (floor, ceiling, 3 walls, left wall)
//  Colour scheme: warm amber / terracotta walls, cream ceiling, dark wood floor
// ─────────────────────────────────────────────────────────────────────────────
void setupRoom()
{
    // colours
    glm::vec3 wallCol(0.82f, 0.68f, 0.50f);  // warm amber / wheat
    glm::vec3 floorCol(0.28f, 0.18f, 0.10f); // dark walnut
    glm::vec3 ceilCol(0.94f, 0.91f, 0.84f);  // off-white cream
    glm::vec3 trim(0.55f, 0.40f, 0.25f);     // skirting / frame colour

    // Room extents
    float W = 5.0f, H = 3.5f, D = 8.0f;

    // Each face: 2 triangles = 6 vertices of (x,y,z, r,g,b)
    auto push = [](vector<float> &v, glm::vec3 p, glm::vec3 c)
    {
        v.push_back(p.x);
        v.push_back(p.y);
        v.push_back(p.z);
        v.push_back(c.r);
        v.push_back(c.g);
        v.push_back(c.b);
    };
    auto quad = [&](vector<float> &v,
                    glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d,
                    glm::vec3 col)
    {
        push(v, a, col);
        push(v, b, col);
        push(v, c, col);
        push(v, c, col);
        push(v, d, col);
        push(v, a, col);
    };

    vector<float> verts;

    float x0 = -W / 2, x1 = W / 2, y0 = 0.0f, y1 = H, z0 = -D / 2, z1 = D / 2;

    // Floor
    quad(verts, {x0, y0, z0}, {x1, y0, z0}, {x1, y0, z1}, {x0, y0, z1}, floorCol);
    // Ceiling
    quad(verts, {x0, y1, z0}, {x0, y1, z1}, {x1, y1, z1}, {x1, y1, z0}, ceilCol);
    // Back wall  (z = z0)
    quad(verts, {x0, y0, z0}, {x0, y1, z0}, {x1, y1, z0}, {x1, y0, z0}, wallCol);
    // Left wall  (x = x0)
    quad(verts, {x0, y0, z0}, {x0, y0, z1}, {x0, y1, z1}, {x0, y1, z0}, wallCol * glm::vec3(0.9f));
    // Right wall (x = x1)
    quad(verts, {x1, y0, z0}, {x1, y1, z0}, {x1, y1, z1}, {x1, y0, z1}, wallCol * glm::vec3(0.9f));

    // Skirting boards (thin quads at floor level, slightly lighter)
    float sk = 0.12f;
    glm::vec3 skCol = trim;
    quad(verts, {x0, y0, z0}, {x0, sk, z0}, {x1, sk, z0}, {x1, y0, z0}, skCol); // back
    quad(verts, {x0, y0, z0}, {x0, y0, z1}, {x0, sk, z1}, {x0, sk, z0}, skCol); // left
    quad(verts, {x1, y0, z0}, {x1, sk, z0}, {x1, sk, z1}, {x1, y0, z1}, skCol); // right

    roomVertexCount = (int)verts.size() / 6;

    glGenVertexArrays(1, &roomVAO);
    glGenBuffers(1, &roomVBO);
    glBindVertexArray(roomVAO);
    glBindBuffer(GL_ARRAY_BUFFER, roomVBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Picture frame (dark wood border around portrait)
// ─────────────────────────────────────────────────────────────────────────────
void setupFrame()
{
    float portW = 1.4f * 0.78f; // matches portrait aspect from the SVG (~portrait)
    float portH = 1.4f;
    float b = 0.07f; // border thickness
    float x0 = -portW / 2 - b, x1 = portW / 2 + b;
    float y0 = -portH / 2 - b, y1 = portH / 2 + b;
    float ix0 = -portW / 2, ix1 = portW / 2;
    float iy0 = -portH / 2, iy1 = portH / 2;
    float z = 0.001f;

    glm::vec3 frameCol(0.25f, 0.15f, 0.07f); // dark mahogany

    auto push6 = [](vector<float> &v, float x, float y, float z, glm::vec3 c)
    {
        v.push_back(x);
        v.push_back(y);
        v.push_back(z);
        v.push_back(c.r);
        v.push_back(c.g);
        v.push_back(c.b);
    };
    auto strip = [&](vector<float> &v,
                     float ax, float ay, float bx, float by,
                     float cx, float cy, float dx, float dy)
    {
        push6(v, ax, ay, z, frameCol);
        push6(v, bx, by, z, frameCol);
        push6(v, cx, cy, z, frameCol);
        push6(v, cx, cy, z, frameCol);
        push6(v, dx, dy, z, frameCol);
        push6(v, ax, ay, z, frameCol);
    };

    vector<float> verts;
    strip(verts, x0, y0, x0, y1, ix0, iy1, ix0, iy0); // left border
    strip(verts, x1, iy0, x1, iy1, ix1, y1, ix1, y0); // right border (fixed winding)
    strip(verts, x0, y1, x1, y1, ix1, iy1, ix0, iy1); // top border
    strip(verts, x0, iy0, ix0, iy0, ix1, y0, x1, y0); // bottom border

    frameVertexCount = (int)verts.size() / 6;

    glGenVertexArrays(1, &frameVAO);
    glGenBuffers(1, &frameVBO);
    glBindVertexArray(frameVAO);
    glBindBuffer(GL_ARRAY_BUFFER, frameVBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

// ─────────────────────────────────────────────────────────────────────────────
//  SHADERS  (embedded as strings so no extra .vs/.fs files needed)
// ─────────────────────────────────────────────────────────────────────────────
const char *vertSrc = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
out vec3 vColor;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main(){
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    vColor = aColor;
}
)";

const char *fragSrc = R"(
#version 330 core
in  vec3 vColor;
out vec4 FragColor;
void main(){
    FragColor = vec4(vColor, 1.0);
}
)";

// ─────────────────────────────────────────────────────────────────────────────
//  Inline shader compile helper (no files needed)
// ─────────────────────────────────────────────────────────────────────────────
unsigned int compileShaderProgram()
{
    auto compile = [](GLenum type, const char *src)
    {
        unsigned int s = glCreateShader(type);
        glShaderSource(s, 1, &src, NULL);
        glCompileShader(s);
        int ok;
        glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
        if (!ok)
        {
            char buf[512];
            glGetShaderInfoLog(s, 512, NULL, buf);
            cout << buf << endl;
        }
        return s;
    };
    unsigned int vs = compile(GL_VERTEX_SHADER, vertSrc);
    unsigned int fs = compile(GL_FRAGMENT_SHADER, fragSrc);
    unsigned int prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Helpers for uniform setting
// ─────────────────────────────────────────────────────────────────────────────
void setMat4(unsigned int prog, const char *name, const glm::mat4 &m)
{
    glUniformMatrix4fv(glGetUniformLocation(prog, name), 1, GL_FALSE, glm::value_ptr(m));
}

// ─────────────────────────────────────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────────────────────────────────────
int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
                                          "3D Gallery Room — Portrait of Nusrat Jahan Jonaki", NULL, NULL);
    if (!window)
    {
        cout << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        cout << "Failed to initialise GLAD\n";
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    unsigned int shaderProg = compileShaderProgram();

    setupRoom();
    setupFrame();
    setupPortraitModel("Nusrat Jahan Jonaki.png");

    // Portrait hangs on the back wall, centred, ~2/3 up the wall
    // Back wall z = -4.0 (z0 = -D/2 = -4.0)
    // Wall centre x=0, portrait centre y = 2.0 (higher up for realistic hanging)
    glm::mat4 portraitModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 2.0f, -3.98f));
    glm::mat4 frameModel = portraitModel; // frame is at the same position

    while (!glfwWindowShouldClose(window))
    {
        float cur = (float)glfwGetTime();
        deltaTime = cur - lastFrame;
        lastFrame = cur;

        processInput(window);

        // Background colour matches ceiling slightly
        glClearColor(0.94f, 0.91f, 0.84f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProg);

        glm::mat4 projection = glm::perspective(
            glm::radians(camera.Zoom),
            (float)SCR_WIDTH / SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();
        setMat4(shaderProg, "projection", projection);
        setMat4(shaderProg, "view", view);

        // Draw room
        setMat4(shaderProg, "model", glm::mat4(1.0f));
        glBindVertexArray(roomVAO);
        glDrawArrays(GL_TRIANGLES, 0, roomVertexCount);

        // Draw picture frame (on top of back wall)
        setMat4(shaderProg, "model", frameModel);
        glBindVertexArray(frameVAO);
        glDrawArrays(GL_TRIANGLES, 0, frameVertexCount);

        // Draw portrait mesh
        setMat4(shaderProg, "model", portraitModel);
        glBindVertexArray(portraitVAO);
        glDrawElements(GL_TRIANGLES, portraitIndexCount, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &roomVAO);
    glDeleteBuffers(1, &roomVBO);
    glDeleteVertexArrays(1, &frameVAO);
    glDeleteBuffers(1, &frameVBO);
    glDeleteVertexArrays(1, &portraitVAO);
    glDeleteBuffers(1, &portraitVBO);
    glDeleteBuffers(1, &portraitEBO);
    glDeleteProgram(shaderProg);


    glfwTerminate();
    return 0;
}
