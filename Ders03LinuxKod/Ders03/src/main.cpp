#define GLFW_INCLUDE_NONE
#include <iostream>
#include "glwindow.hpp"
#include<glm/glm.hpp>
#include"glad/glad.h"
#include"shaderprogram.hpp"
#include "vertexarrayobject.hpp"
#include "vertexbuffer.hpp"
using namespace std;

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
   
  
  
    graf::GLWindow window;
    window.create(800,600);


    graf::ShaderProgram program;
    graf::VertexBuffer vb;
    graf::VertexArrayObject va;


    program.create();
    program.attachShader("./shaders/vertex.glsl");
    program.attachShader("./shaders/fragment.glsl");
    program.link();
    program.addUniform("uMoveX");

    vb.create(vertices,sizeof(vertices));
 
    va.create();
    va.bindVertexBuffer(vb);
    va.addVertexAttribute(graf::VertexAttributeType::Position);
    va.addVertexAttribute(graf::VertexAttributeType::Color);
    va.activateAllAttributes();

    float x = 0.0f;
    window.setRenderFunction([&]{
         //oluşturulacak resim başlangıç rengine boyanıyor
        glClearColor(0.0f, 0.4f, 0.7f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        //çizimde kullanılacak olan program nesnesi aktif ediliyor
        program.use();
        program.setFloat("uMoveX",x);
        //çizimde kullanılacak olan Vertex array object aktif ediliyor
        va.bind();
       
        //çizim komutu gönderiliyor
        glDrawArrays(GL_TRIANGLES, 0, 6);

        x+=0.002f;
       
    });


    window.start();
    program.unuse();
    program.destroy();
    exit(EXIT_SUCCESS);
}