#ifndef VertexAttributeType_hpp
#define VertexAttributeType_hpp

namespace graf
{
    enum class VertexAttributeType
    {
        Position,
        Color,
        Normal
    };
    class VertexAttribute
    {
    public:
        VertexAttributeType type;
        unsigned int location;

    };
}

#endif