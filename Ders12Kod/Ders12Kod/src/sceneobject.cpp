#include "sceneobject.hpp"
#include "transform.hpp"
namespace graf
{
    SceneObject::SceneObject()
    {
        transform= new Transform();
        m_name = "Empty";

    }
    SceneObjectType SceneObject::getType() const
    {
        return m_type;
    }
    string SceneObject::getName() const
    {
        return m_name;
    }
}