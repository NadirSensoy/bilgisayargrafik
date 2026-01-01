#ifndef ShaderFile_hpp
#define ShaderFile_hpp
#include<string>
#include<iostream>
namespace graf
{
    using namespace std;
    class ShaderFile
    {
    public:
        ShaderFile(const string& fileName);
        unsigned int getShaderType();
        string getShaderCode(); 
    private:
        string m_shaderCode;    
        unsigned int m_shaderType;
    };
}

#endif