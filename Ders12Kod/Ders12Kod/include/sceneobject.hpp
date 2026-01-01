#pragma once
#include<string>
using namespace std;
namespace graf
{

    enum class SceneObjectType
    {
        Empty,
        Model,
        Camera,
        Light
    };


    class Transform;
    class SceneObject
    {
    public:
        SceneObject();
        Transform* transform;

        SceneObjectType getType() const;
        string getName()const;
    protected:
        SceneObjectType m_type;
        string m_name;

    };
}