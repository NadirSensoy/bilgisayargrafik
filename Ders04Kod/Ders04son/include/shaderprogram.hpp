#pragma once
#include <string>
#include<unordered_map>
namespace graf
{
    using namespace std;
    class ShaderProgram
    {
        
    public:
        void create();
        void attachShader(const string& fileName);
        void use();
        void unuse();
        void link();
        void addVariable(const string& varName);
        void setFloat(const string& varName,float value);
        string getErrorMessage(unsigned int shaderId,unsigned int shaderType);
    private:
        unsigned int m_id;
        unordered_map<string,unsigned int> m_variables;
    };
}
