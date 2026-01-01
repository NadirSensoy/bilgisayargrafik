#include "shaderfile.hpp"
#include<fstream>
#include "glad/glad.h"
namespace graf
{
    ShaderFile::ShaderFile(const string& fileName)
    {
        ifstream file(fileName.c_str());
        string shaderType;

        if(file.is_open())
        {

            file>>shaderType;
            
            char readChar;

            while((readChar=file.get())!=EOF)
            {
                m_shaderCode+=readChar;
            }
        
            file.close();
        }

        if(shaderType=="VertexShader")
        {
            m_shaderType=GL_VERTEX_SHADER;
        }
        if(shaderType=="FragmentShader")
        {
            m_shaderType=GL_FRAGMENT_SHADER;
        }
    }
    unsigned int ShaderFile::getShaderType()
    {
        return m_shaderType;
    }
    string ShaderFile::getShaderCode()
    {
        return m_shaderCode;
    }
    int deneme = 5;
}