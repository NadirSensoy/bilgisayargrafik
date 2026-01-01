#define GLM_ENABLE_EXPERIMENTAL
#include "glwindow.hpp"

#include<glm/glm.hpp>
#include "shaderprogram.hpp"
#include "vertexbuffer.hpp"
#include "vertexarrayobject.hpp"
#include "meshloader.hpp"
#include "texturemanager.hpp"
#include <glm/gtx/transform.hpp>
#include<imgui/imgui.h>
using namespace std;
void printMatrix(const glm::mat4& mtx)
{
    if (ImGui::BeginTable("Matrix", 4, ImGuiTableFlags_Resizable | ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_Borders))
    {
                
                
        ImGui::TableNextRow();
        ImGui::TableNextColumn(); ImGui::Text("%-.3f",mtx[0][0]);
        ImGui::TableNextColumn(); ImGui::Text("%-.3f",mtx[1][0]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[2][0]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[3][0]);
        ImGui::TableNextRow();
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[0][1]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[1][1]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[2][1]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[3][1]);
        ImGui::TableNextRow();
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[0][2]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[1][2]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[2][2]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[3][2]);
        ImGui::TableNextRow();
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[0][3]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[1][3]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[2][3]);
        ImGui::TableNextColumn(); ImGui::Text("%.3f",mtx[3][3]);
        ImGui::EndTable();
    }
}
glm::mat4 projectionMatrix(float fov,float aspect,float n,float f)
{
    glm::mat4 mtxProj(0);
    float tanHalfFov = tan(fov/2.0f);
    mtxProj[0][0] = 1.0f/(aspect*tanHalfFov); //parantezi unutma sonuç değişiyor.
    mtxProj[1][1] = 1.0f/tanHalfFov;
    mtxProj[2][2] = (f+n)/(f-n);
    mtxProj[2][3] = 1.0f;
    mtxProj[3][2] = -2*f*n/(f-n);
    return mtxProj;
}

int main(int arc,char** argv)
{
    graf::GLWindow window;
    window.create(1600,900);
    graf::ShaderProgram program;
    program.create();
    program.attachShader("./shaders/vertex.glsl");
    program.attachShader("./shaders/fragment.glsl");
    program.link();
    program.addVariable("uTransformationMatrix");
    program.addVariable("uProjectionMatrix");
    graf::VertexArrayObject* vao;
    graf::MeshLoader meshLoader;

    vao= meshLoader.loadMeshFromFile("./meshes/cube.mesh");
    glm::mat4 mtxProj(0);
    glm::mat4 mtxWorld(0);
    glm::mat4 mtxCam(0);
    glm::vec3 position(0);


    glm::vec3 camPos(0.0f,3.0f,-6.0f);
    glm::vec3 camLook(0.0f,0.0f,1.0f);
    glm::vec3 camUp(0.0f,1.0f,0.0f);

    float angle = 0.0f;
    float scale = 1.0f;
    float fov = 60.0f;
    float n=1.0f;
    float f=100.0f;
    float w = 1600.0f;
    float h = 900.0f;
    //---------------------------------------------------------------------------
    //                  KAPLAMA YÜKLENİYOR 
    //---------------------------------------------------------------------------    


    string textureContainer = "container.jpg";
    graf::TextureManager::addTextureFromFile(textureContainer);
 
   

    //---------------------------------------------------------------------------
    //                  KLAVYE FONKSİYONU
    //---------------------------------------------------------------------------    



    window.setKeyboardFunction([&](int key,int action){
        if(key==GLFW_KEY_LEFT)            ;
        if(key==GLFW_KEY_RIGHT)            ;
      

    });
    

    window.setGuiFunction([&](){
                    
        ImGui::Begin("Deneme");


        if(ImGui::CollapsingHeader("Transformation"))
        {
            ImGui::SliderFloat3("Position",&position.x,-5.0f,5.0f,"%.1f");
            ImGui::SliderAngle("Angle",&angle);
            ImGui::SliderFloat("Scale",&scale,1.0f,5.0f,"%.1f");
            
            ImGui::Text("World Matrix");
            printMatrix(mtxWorld);
        }
        if(ImGui::CollapsingHeader("Camera"))
        {
            if(ImGui::SliderFloat3("CamPosition",&camPos.x,-5.0f,5.0f,"%.1f"))
            {
                camLook=camPos+glm::vec3(0.0f,0.0f,1.0f);
            }
            
            ImGui::Text("Camera Matrix");
            printMatrix(mtxCam);
        }
        if(ImGui::CollapsingHeader("Projection"))
        {
            
            ImGui::SliderFloat("Fov",&fov,0.0f,180.0f,"%.0f");
            ImGui::SliderFloat("near",&n,0.1f,5.0f,"%.1f");
            ImGui::SliderFloat("far",&f,1.0f,500.0f,"%.1f");
            ImGui::SliderFloat("width",&w,100.0f,2000.0f,"%.0f");
            ImGui::SliderFloat("height",&h,100.0f,2000.0f,"%.0f");
            ImGui::Text("Projection Matrix");
            printMatrix(mtxProj);
        }    

        ImGui::End();
    
    });


    window.setRenderFunction([&](){
        graf::TextureManager::activateTexture(textureContainer);
        mtxCam = glm::lookAtLH(camPos,camLook,camUp);
        mtxProj = glm::perspectiveLH(glm::radians(fov),(w/h),n,f);
        glm::mat4 mtxTranslate= glm::translate(position);
        glm::mat4 mtxRotate= glm::rotate(angle, glm::vec3(0.0f,1.0f,0.0f));
        glm::mat4 mtxScale= glm::scale(glm::vec3(scale,scale,scale));
        mtxWorld = mtxTranslate*mtxRotate*mtxScale;
        //çizimde kullanılacak olan program nesnesi aktif ediliyor
        program.use();
        program.setMat4("uTransformationMatrix",mtxWorld);
        program.setMat4("uProjectionMatrix",mtxProj*mtxCam);
        //çizimde kullanılacak olan Vertex array object aktif ediliyor
        vao->bind();
        //çizim komutu gönderiliyor
         glDrawArrays(GL_TRIANGLES, 0, 36);
       
       
        
    });

    window.begin();
    exit(EXIT_SUCCESS);
}