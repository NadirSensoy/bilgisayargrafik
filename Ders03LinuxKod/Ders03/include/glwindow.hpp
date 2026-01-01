#ifndef GLWindow_hpp
#define GLWindow_hpp

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "functiontypes.hpp"
namespace graf
{
    class GLWindow
    {
    public:
        int create(unsigned int width,unsigned int height);

        void setRenderFunction(RenderFunction renderFunction);
        void setInitFunction(InitFunction initFunction);
        void start();
    private:
        GLFWwindow* m_window;
        void gameLoop();

        RenderFunction  m_renderFunction;
        InitFunction    m_initFunction;
    };
}

#endif