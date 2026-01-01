#define GLFW_INCLUDE_NONE
#include <iostream>
#include <GLFW/glfw3.h>
#include<glm/glm.hpp>
#include"glad/glad.h"
using namespace std;

//vertex shader kaynak kodu
char* vssource =
"#version 330 core\n                        "                         
"layout (location = 0) in vec3 inPosition;  "
"layout (location = 1) in vec4 inColor;     "   //renk bilgisi 1 numaralı etiketten alınacaktır.
"out vec4 color;                            "   //fragment shader'a gönderilecek renk bilgisi
"void main()                                "
"{                                          "
"   gl_Position = vec4(inPosition, 1.0);    "
"   color=inColor;                          "
"}                                          ";
//fragment shader kaynak kodu
char* fssource =
"#version 330 core\n                                    "
"out vec4 fragColor;                                    "
"in vec4 color;                                         "//vertex shader dan alınan renk bilgisi
"void main()                                            "   
"{                                                      "
"   fragColor = color;                                  "
"}                                                      ";

/*
    üçgen noktaları
    her nokta içerisinde  pozisyon(vec3), color(vec4)
    bulunmaktadır.
*/
float vertices[] = {
    -0.7f, -0.7f, 0.0f,1.0f,0.0f,0.0f,1.0f,
    -0.3f, -0.1f, 0.0f,0.0f,0.0f,1.0f,1.0f,
     0.0f,  -0.8f, 0.0f,0.0f,1.0f,0.0f,1.0f,

    0.7f, 0.7f, 0.0f,1.0f,0.0f,0.0f,1.0f,
    0.3f, 0.1f, 0.0f,0.0f,0.0f,1.0f,1.0f,
    0.0f, 0.8f, 0.0f,0.0f,1.0f,0.0f,1.0f,     
}; 


unsigned int fragmentShader;
unsigned int vertexShader;
unsigned int shaderProgram;
unsigned int VBO;
unsigned int VAO;

void error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}
int main(int arc,char** argv)
{
    if(!glfwInit())
    {
        glfwTerminate();
        exit(EXIT_FAILURE);

    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwSetErrorCallback(error_callback);

    GLFWwindow* window = glfwCreateWindow(640, 480, "My Title", NULL, NULL);
    if (!window)
    {
        // Window or OpenGL context creation failed
    }
   

    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }  

     cout<<vssource<<endl;
    //vertex shader oluşsturuluyor
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vssource, NULL);
    glCompileShader(vertexShader);

    //Fragment Shader Oluşturuluyor
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fssource, NULL);
    glCompileShader(fragmentShader);

    //Program nesnesi oluşturuluyor ve shader nesneleri yükleniyor    
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    //vertex array object oluşturuluyor
    glGenVertexArrays(1, &VAO); 

    //vertex buffer object oluşuruluyor
    glGenBuffers(1,&VBO);

    //vertex array object aktif edildi.
    glBindVertexArray(VAO);
    //vertex buffer nesnesi aktif edildi. (aktif olan vao ya bağlandı)
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    //vertex buffer'a nokta bilgileri ytollanıyor
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
    //gönderilen vertex'e ait özellikler etiketleniyor
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*7, (void*)0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(float)*7, (void*)(sizeof(float)*3));
    //özellik  etiket i aktif ediliyor.
    glEnableVertexAttribArray(0); 
    glEnableVertexAttribArray(1); 

    while (!glfwWindowShouldClose(window))
    {
        //oluşturulacak resim başlangıç rengine boyanıyor
        glClearColor(0.0f, 0.4f, 0.7f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        //çizimde kullanılacak olan program nesnesi aktif ediliyor
        glUseProgram(shaderProgram);
        //çizimde kullanılacak olan Vertex array object aktif ediliyor
        glBindVertexArray(VAO);
        //çizim komutu gönderiliyor
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    exit(EXIT_SUCCESS);
}