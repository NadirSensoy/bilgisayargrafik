#include "sceneobject.hpp"
#include "transform.hpp"
namespace graf
{
    SceneObject::SceneObject()
    {
        transform= new Transform();

    }
    SceneObjectType SceneObject::getType() const
    {
        return SceneObjectType();
    }
}