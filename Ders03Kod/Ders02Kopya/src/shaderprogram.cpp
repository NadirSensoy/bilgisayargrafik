#include  "shaderprogram.hpp"
#include <glad/glad.h>
#include<fstream>
#include<iostream>
#include<sstream>
#include "shaderfile.hpp"
namespace graf
{
    int index=0;
    using namespace std;
    void ShaderProgram::create()
    {
        m_programId = glCreateProgram();
    }
    void ShaderProgram::attachShader(const string& fileName)
    {
        ShaderFile shaderfile(fileName);
        unsigned int shaderType = shaderfile.getShaderType();
        string sourceCode = shaderfile.getShaderCode();

        unsigned int shaderId = glCreateShader(shaderfile.getShaderType());

        const char* chSourceCode = &sourceCode[0];

        glShaderSource(shaderId,1,&chSourceCode,0);

        glCompileShader(shaderId);

        cout<<getErrorMessage(shaderId,shaderType);

        glAttachShader(m_programId,shaderId);
        glDeleteShader(shaderId);
    }
    string ShaderProgram::getErrorMessage(unsigned int shaderId,unsigned int shaderType)
    {
        int isCompiled;
        char log[512];
        string errorMessage;
        glGetShaderiv(shaderId,GL_COMPILE_STATUS,&isCompiled);

        if(!isCompiled)
        {
            glGetShaderInfoLog(shaderId,512,0,log);
            std::string strType;
            switch(shaderType)
            {
            case GL_VERTEX_SHADER:
                strType="Vertex Shader";
                break;
            case GL_FRAGMENT_SHADER:
                strType="Fragment Shader";
                break;      
            }
            errorMessage="Shader Type:"+strType+" "+log;
        }
        return errorMessage;
    }
    void ShaderProgram::addUniform(const string& varName)
    {
        m_uniformMap[varName] = glGetUniformLocation(m_programId,varName.c_str());
    }
    void ShaderProgram::setFloat(const string& varName,float value)
    {
        glUniform1f(m_uniformMap[varName],value);
    }
    void ShaderProgram::link()
    {
        glLinkProgram(m_programId);
    }
    void ShaderProgram::use()
    {
        glUseProgram(m_programId);
    }
    void ShaderProgram::unuse()
    {
        glUseProgram(0);
    }
    void ShaderProgram::destroy()
    {
        glDeleteProgram(m_programId);
    }
   
}