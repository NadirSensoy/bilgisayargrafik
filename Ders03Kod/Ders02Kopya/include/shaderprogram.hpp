#ifndef ShaderProgram_hpp
#define ShaderProgram_hpp
#include<string>
#include<unordered_map>
using namespace std;
namespace graf
{
    class ShaderProgram
    {
    public:

        void create();
        void attachShader(const string& filename);
        void link();
        void use();
        void unuse();
        void destroy();
        void addUniform(const string& varName);
        void setFloat(const string& varName,float value);
    private:
        string getErrorMessage(unsigned int shaderId,unsigned int shaderType);
        unsigned int m_programId;
        unordered_map<string,unsigned int> m_uniformMap;

    };
}


#endif