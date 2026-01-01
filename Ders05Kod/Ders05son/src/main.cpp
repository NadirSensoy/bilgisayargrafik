#define GLM_ENABLE_EXPERIMENTAL
#include "glwindow.hpp"

#include<glm/glm.hpp>
#include "shaderprogram.hpp"
#include "vertexbuffer.hpp"
#include "vertexarrayobject.hpp"
#include "meshloader.hpp"
#include <glm/gtx/transform.hpp>
using namespace std;

int main(int arc,char** argv)
{
    graf::GLWindow window;
    window.create(800,600);
    graf::ShaderProgram program;
    program.create();
    program.attachShader("./shaders/vertex.glsl");
    program.attachShader("./shaders/fragment.glsl");
    program.link();
    program.addVariable("uTransformationMatrix");
    program.addVariable("uProjectionMatrix");
    graf::VertexArrayObject* vao;
    graf::MeshLoader meshLoader;

    vao= meshLoader.loadMeshFromFile("./meshes/ucgenler.mesh");
    
   
    float x= 0.0f;
    float angle = 0.0f;
    float scale = 1.0f;
    window.setKeyboardFunction([&](int key,int action){
        if(key==GLFW_KEY_LEFT)            x+=0.01f;
        if(key==GLFW_KEY_RIGHT)            x-=0.01f;
      

    });
    
    window.setRenderFunction([&](){
        glm::mat4 mtxProj = glm::perspective(glm::radians(60.0f),1.33f,1.0f,100.0f);
        glm::mat4 mtxTranslate= glm::translate(glm::vec3(x,0.0f,0.0f));
        glm::mat4 mtxRotate= glm::rotate(glm::radians(angle), glm::vec3(0.0f,0.0f,angle));
        glm::mat4 mtxScale= glm::scale(glm::vec3(scale,scale,1.0f));
        glm::mat4 mtxTransformationMatrix = mtxTranslate*mtxRotate*mtxScale;
        //çizimde kullanılacak olan program nesnesi aktif ediliyor
        program.use();
        program.setMat4("uTransformationMatrix",mtxTransformationMatrix);
        program.setMat4("uProjectionMatrix",mtxProj);
        //çizimde kullanılacak olan Vertex array object aktif ediliyor
        vao->bind();
        //çizim komutu gönderiliyor
        glDrawArrays(GL_TRIANGLES, 0, 6);
        mtxTranslate= glm::translate(glm::vec3(-x,0.0f,0.0f));
        mtxRotate= glm::rotate(glm::radians(angle), glm::vec3(0.0f,angle,0.0f));
        mtxTransformationMatrix = mtxTranslate*mtxRotate*mtxScale;
        program.setMat4("uTransformationMatrix",mtxTransformationMatrix);
        //glDrawArrays(GL_TRIANGLES, 3, 6);
        angle+=0.01f;
        scale+=0.0001f;
    });

    window.begin();
    exit(EXIT_SUCCESS);
}