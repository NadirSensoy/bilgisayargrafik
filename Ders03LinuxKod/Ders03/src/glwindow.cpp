#include "glwindow.hpp"

#include<iostream>
namespace graf
{
    int GLWindow::create(unsigned int width,unsigned int height)
    {   
        if(!glfwInit())
        {
            glfwTerminate();
            exit(EXIT_FAILURE);
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_window = glfwCreateWindow(width, height, "My Title", NULL, NULL);

        if (!m_window )
        {
            // Window or OpenGL context creation failed
        }
        glfwMakeContextCurrent(m_window);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cout << "Failed to initialize GLAD" << std::endl;
            return -1;
        }  
        cout<<"Hata Kodu:"<<glGetError()<<endl;
        return 1;

        
    }
    void GLWindow::start()
    {
        //m_initFunction();
       
        gameLoop();

        glfwDestroyWindow(m_window);
        glfwTerminate();
    }
    void GLWindow::setInitFunction(InitFunction initFunction)
    {
        m_initFunction = initFunction;
    }
    void GLWindow::gameLoop()
    {
        while (!glfwWindowShouldClose(m_window))
        {
           
            m_renderFunction();

            glfwSwapBuffers(m_window);
            glfwPollEvents();
        }
    }
    void GLWindow::setRenderFunction(RenderFunction renderFunction)
    {
        m_renderFunction= renderFunction;
    }
}