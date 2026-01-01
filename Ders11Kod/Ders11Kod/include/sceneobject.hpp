#pragma once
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
    private:
        SceneObjectType m_type;

    };
}