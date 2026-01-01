#define GLM_ENABLE_EXPERIMENTAL
#include "glwindow.hpp"

#include<glm/glm.hpp>
#include "shaderprogram.hpp"
#include "vertexbuffer.hpp"
#include "vertexarrayobject.hpp"
#include "meshloader.hpp"
#include "texturemanager.hpp"
#include "transform.hpp"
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
    program.addVariable("uWorldMatrix");
    program.addVariable("uProjectionMatrix");
    graf::VertexArrayObject* vao;
    graf::MeshLoader meshLoader;
    graf::Transform transform[2];
    graf::Transform cameraTransform;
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
        if(key==GLFW_KEY_A) cameraTransform.moveLeft();
        if(key==GLFW_KEY_D)cameraTransform.moveRight()          ;
        if(key==GLFW_KEY_W) cameraTransform.moveForward()       ;
        if(key==GLFW_KEY_S)cameraTransform.moveBackward()        ;     

    });
    double oldX;
    double oldY;
    window.mouseCursorPosition(oldX,oldY);
    bool isRightButtonPressed = false;
    window.setMouseButtonFunction([&](int button, int action, int mods ){
        
    
    });



    window.setMouseMoveFunction([&](double x,double y){



        double dx = x-oldX;
        double dy = y-oldY;
        if(window.isMouseRightButtonPressed())
        {
            cameraTransform.euler.y+=dx;
            cameraTransform.euler.x+=dy;
        }

        cout<<dx<<","<<-dy<<endl;
        oldX = x;
        oldY =y ;
    });

    window.setGuiFunction([&](){
                    
        ImGui::Begin("Deneme");

        ImGui::PushID(100);
        if(ImGui::CollapsingHeader("Transformation[0]"))
        {
            ImGui::SliderFloat3("Position",&transform[0].position.x,-15.0f,15.0f,"%.1f");
            ImGui::SliderFloat3("Rotation",&transform[0].euler.x,-360.0f,360.0f,"%.1f");
            ImGui::SliderFloat3("Scale",&transform[0].scale.x,0.1f,5.0f,"%.1f");
            ImGui::Checkbox("IsIntrinsic",&transform[0].isInstrinsic);

            ImGui::Text("World Matrix");
            printMatrix(transform[0].worldMatrix);

        }
        ImGui::PopID();
        ImGui::PushID(101);
        if(ImGui::CollapsingHeader("Transformation[1]"))
        {
            ImGui::SliderFloat3("Position",&transform[1].position.x,-15.0f,15.0f,"%.1f");
            ImGui::SliderFloat3("Rotation",&transform[1].euler.x,-360.0f,360.0f,"%.1f");
            ImGui::SliderFloat3("Scale",&transform[1].scale.x,0.1f,5.0f,"%.1f");
            ImGui::Checkbox("IsIntrinsic",&transform[1].isInstrinsic);
            ImGui::Text("World Matrix");
            printMatrix(transform[1].worldMatrix);
        }  
        ImGui::PopID();      
        if(ImGui::CollapsingHeader("Camera"))
        {
            ImGui::SliderFloat3("CamPosition",&cameraTransform.position.x,-15.0f,15.0f,"%.1f");
            ImGui::SliderFloat3("Rotation",&cameraTransform.euler.x,-360.0f,360.0f,"%.1f");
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
       
        mtxProj = glm::perspectiveLH(glm::radians(fov),(w/h),n,f);
            
        cameraTransform.updateRotation();
        cameraTransform.update();
        mtxCam = cameraTransform.inverseTransform();
        
        transform[0].updateRotation();
        
        transform[0].update();

         transform[1].updateRotation();
       transform[1].update();
        //çizimde kullanılacak olan program nesnesi aktif ediliyor
        program.use();
         program.setMat4("uProjectionMatrix",mtxProj*mtxCam);
       
       
        //çizimde kullanılacak olan Vertex array object aktif ediliyor
        vao->bind();
        //çizim komutu gönderiliyor

         program.setMat4("uWorldMatrix",transform[0].worldMatrix);
        vao->draw();
       
         program.setMat4("uWorldMatrix",transform[1].worldMatrix);
          vao->draw();    
        
    });

    window.begin();
    exit(EXIT_SUCCESS);
}