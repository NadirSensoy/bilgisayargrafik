#pragma once
#include<vector>
namespace graf
{
    enum class VertexAttributeType
    {
        Position,
        Color,
        Texture,
        Normal
    };
    class VertexBuffer;
    class VertexArrayObject
    {
    public:
        VertexArrayObject();
        void create();
        void setVertexBuffer(VertexBuffer* vb);
        void bind();
        void unbind();
        void addAttributes(VertexAttributeType newType);
        void activateAttributes();
    private:
        unsigned int m_id;
        VertexBuffer* m_vbo;
        unsigned int m_vertexSize;
        std::vector<VertexAttributeType> m_attributes;
    };
}