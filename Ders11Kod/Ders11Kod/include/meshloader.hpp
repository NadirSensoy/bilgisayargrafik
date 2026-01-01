#pragma once
#include<string>
#include<vector>
#include <unordered_map>
using namespace std;
namespace graf
{
    class VertexArrayObject;
    class MeshLoader
    {
    public:
        static VertexArrayObject* loadMeshFromFile(const string& fileName);
    private:
        static int getVertexFloatCount(const vector<string>& attributes);

        MeshLoader();
        static MeshLoader* m_instance;
        static MeshLoader* getInstance();
        unordered_map<string,VertexArrayObject*>  m_vaos;             
    }; 
}