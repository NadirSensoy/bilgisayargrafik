#include "glwindow.hpp"

#include<glm/glm.hpp>
#include "shaderprogram.hpp"
#include "vertexbuffer.hpp"
#include "vertexarrayobject.hpp"
using namespace std;


float vertices[] = {
    -0.7f, -0.7f, 0.0f,1.0f,0.0f,0.0f,1.0f,
    -0.3f, -0.1f, 0.0f,0.0f,0.0f,1.0f,1.0f,
     0.0f,  -0.8f, 0.0f,0.0f,1.0f,0.0f,1.0f,

    0.7f, 0.7f, 0.0f,1.0f,0.0f,0.0f,1.0f,
    0.3f, 0.1f, 0.0f,0.0f,0.0f,1.0f,1.0f,
    0.0f, 0.8f, 0.0f,0.0f,1.0f,0.0f,1.0f,     
}; 

int main(int arc,char** argv)
{
    graf::GLWindow window;
    window.create(640,480);
    graf::ShaderProgram program;
    program.create();
    program.attachShader("./shaders/vertex.glsl");
    program.attachShader("./shaders/fragment.glsl");
    program.link();
    program.addVariable("uMoveX");

    graf::VertexBuffer vbo;
    graf::VertexArrayObject vao;

    
    vbo.create(vertices,sizeof(vertices));
    vbo.bind();
    vao.create();
    vao.setVertexBuffer(&vbo);
    vao.addAttributes(graf::VertexAttributeType::Position);
    vao.addAttributes(graf::VertexAttributeType::Color);
    vao.activateAttributes();

    float x= 0.0f;
    window.setKeyboardFunction([&](int key,int action){
        if(key==GLFW_KEY_LEFT)            x+=0.01f;
        if(key==GLFW_KEY_RIGHT)            x-=0.01f;

    });
    window.setRenderFunction([&](){

        //çizimde kullanılacak olan program nesnesi aktif ediliyor
        program.use();
        program.setFloat("uMoveX",x);
        //çizimde kullanılacak olan Vertex array object aktif ediliyor
        vao.bind();
        //çizim komutu gönderiliyor
        glDrawArrays(GL_TRIANGLES, 0, 3);

        program.setFloat("uMoveX",-x);
        glDrawArrays(GL_TRIANGLES, 3, 6);

    });

    window.begin();
    exit(EXIT_SUCCESS);
}